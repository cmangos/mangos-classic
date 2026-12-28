/*
 * This file is part of the CMaNGOS Project. See AUTHORS file for Copyright information
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 2 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program; if not, write to the Free Software
 * Foundation, Inc., 59 Temple Place, Suite 330, Boston, MA  02111-1307  USA
 */

#include "QueryResultSqlite.h"
#include <cmath>
#include <cstdint>
#include <cstring>
#include <ctime>
#ifndef DO_POSTGRESQL
#include <sqlite3.h>

#include "Util/Util.h"
#include "Policies/Singleton.h"
#include "Platform/Define.h"
#include "Multithreading/Threading.h"
#include "DatabaseEnv.h"
#include "Util/Timer.h"
#include "DatabaseSqlite.h"

SQLiteConnection::~SQLiteConnection()
{
    FreePreparedStatements();
    sqlite3_exec(mSqlite, "PRAGMA optimize;", 0, 0, 0);
    sqlite3_close(mSqlite);
}

namespace
{
    void ResultText(sqlite3_context* context, std::string const& text)
    {
        sqlite3_result_text(context, text.c_str(), int(text.size()), SQLITE_TRANSIENT);
    }

    // Local time, as MySQL gives it
    std::string DateText(time_t date)
    {
        tm fields;
#ifdef _WIN32
        if (localtime_s(&fields, &date) != 0)
            return {};
#else
        if (!localtime_r(&date, &fields))
            return {};
#endif
        char text[32];
        return std::string(text, strftime(text, sizeof(text), "%Y-%m-%d %H:%M:%S", &fields));
    }

    // NOW()
    void Now(sqlite3_context* context, int, sqlite3_value**)
    {
        ResultText(context, DateText(time(nullptr)));
    }

    // UNIX_TIMESTAMP()
    void UnixTimestamp(sqlite3_context* context, int, sqlite3_value**)
    {
        sqlite3_result_int64(context, time(nullptr));
    }

    // FROM_UNIXTIME(seconds)
    void FromUnixTime(sqlite3_context* context, int, sqlite3_value** values)
    {
        if (sqlite3_value_type(values[0]) != SQLITE_NULL)
            ResultText(context, DateText(time_t(sqlite3_value_int64(values[0]))));
    }

    // CONCAT(text, ...): NULL when one of them is, contrary to the one that SQLite has since 3.44
    void Concat(sqlite3_context* context, int count, sqlite3_value** values)
    {
        std::string text;
        for (int i = 0; i < count; ++i)
        {
            unsigned char const* value = sqlite3_value_text(values[i]);
            if (!value)
                return;

            text.append(reinterpret_cast<char const*>(value), size_t(sqlite3_value_bytes(values[i])));
        }
        ResultText(context, text);
    }

    // POW(base, exponent): SQLite only has it when it was built with its math functions
    void Pow(sqlite3_context* context, int, sqlite3_value** values)
    {
        if (sqlite3_value_type(values[0]) != SQLITE_NULL && sqlite3_value_type(values[1]) != SQLITE_NULL)
            sqlite3_result_double(context, std::pow(sqlite3_value_double(values[0]), sqlite3_value_double(values[1])));
    }
}

bool SQLiteConnection::AddMySQLFunctions(sqlite3* sqlite)
{
    auto const add = [sqlite](char const* name, int parameters, void (*function)(sqlite3_context*, int, sqlite3_value**))
    {
        return sqlite3_create_function(sqlite, name, parameters, SQLITE_UTF8, nullptr, function, nullptr, nullptr) == SQLITE_OK;
    };

    return add("NOW", 0, Now) && add("UNIX_TIMESTAMP", 0, UnixTimestamp) && add("FROM_UNIXTIME", 1, FromUnixTime)
        && add("CONCAT", -1, Concat) && add("POW", 2, Pow);
}

bool SQLiteConnection::Initialize(const char* infoString)
{
    // no SQLITE_OPEN_CREATE: a wrong path would give an empty database
    if (sqlite3_open_v2(infoString, &mSqlite, SQLITE_OPEN_READWRITE, nullptr) != SQLITE_OK)
    {
        sLog.outError("Could not open the SQLite database '%s': %s. For MySQL or MariaDB, the setting is "
                      "\"hostname;port;username;password;database\".", infoString, sqlite3_errmsg(mSqlite));
        return false;
    }
    // realmd and mangosd share the login database, and each process opens several connections: a statement, the pragmas
    // below included, waits this long for a lock held by another connection before it fails with SQLITE_BUSY.
    sqlite3_busy_timeout(mSqlite, 5000);
    sqlite3_exec(mSqlite, "PRAGMA journal_mode=WAL;", 0, 0, 0);
    sqlite3_exec(mSqlite, "PRAGMA synchronous=1;", 0, 0, 0);
    sqlite3_exec(mSqlite, "PRAGMA secure_delete=off;", 0, 0, 0);
    sqlite3_exec(mSqlite, "PRAGMA encoding='UTF-8';", 0, 0, 0);

    if (!AddMySQLFunctions(mSqlite))
    {
        sLog.outError("Could not prepare the SQLite database '%s': %s", infoString, sqlite3_errmsg(mSqlite));
        return false;
    }

    DETAIL_LOG("Connected to SQLite database at %s", infoString);

    return true;
}

bool SQLiteConnection::_Query(const char* sql, sqlite3_stmt** pStmt)
{
    if (!mSqlite)
        return false;

    uint32 _s = WorldTimer::getMSTime();
    int result;
    result = sqlite3_prepare_v2(mSqlite, sql, -1, pStmt, NULL);
    if (result != SQLITE_OK) {
        sLog.outErrorDb("SQL: %s", sql);
        sLog.outErrorDb("query ERROR: %s", sqlite3_errmsg(mSqlite));
        return false;
    }

    return true;
}

std::unique_ptr<QueryResult> SQLiteConnection::Query(const char* sql)
{
    sqlite3_stmt* stmt = nullptr;
    if (!_Query(sql, &stmt))
        return nullptr;

    auto queryResult = std::make_unique<QueryResultSqlite>(stmt);

    if (queryResult->NextRow())
        return queryResult;
    return nullptr;
}

QueryNamedResult* SQLiteConnection::QueryNamed(const char* sql)
{
    uint64 rowCount = 0;
    uint32 fieldCount = 0;

    sqlite3_stmt* stmt = nullptr;

    if (!_Query(sql, &stmt))
        return nullptr;

    fieldCount = sqlite3_column_count(stmt);

    QueryFieldNames names(fieldCount);
    for (uint32 i = 0; i < fieldCount; ++i)
        names[i] = sqlite3_column_name(stmt, i);

    QueryResultSqlite* queryResult = new QueryResultSqlite(stmt);

    queryResult->NextRow();
    return new QueryNamedResult(queryResult, names);
}

bool SQLiteConnection::Execute(const char* sql)
{
    if (!mSqlite)
        return false;

    {
        uint32 _s = WorldTimer::getMSTime();
        sqlite3_stmt* stmt = nullptr;

        int result;
        result = sqlite3_prepare_v2(mSqlite, sql, -1, &stmt, nullptr);
        if (result != SQLITE_OK)
        {
            sLog.outErrorDb("SQL: %s", sql);
            sLog.outErrorDb("SQL ERROR: %s", sqlite3_errmsg(mSqlite));
            return false;
        }
        result = sqlite3_step(stmt);
        if (result != SQLITE_DONE && result != SQLITE_OK)
        {
            sLog.outErrorDb("SQL: %s", sql);
            sLog.outErrorDb("SQL ERROR: %s", sqlite3_errmsg(mSqlite));
            // A statement that is not finalized keeps the implicit transaction of the connection open: the writes that
            // follow on this connection would never be committed and would keep the database locked.
            sqlite3_finalize(stmt);
            return false;
        }
        sqlite3_finalize(stmt);
        DEBUG_FILTER_LOG(LOG_FILTER_SQL_TEXT, "[%u ms] SQL: %s", WorldTimer::getMSTimeDiff(_s, WorldTimer::getMSTime()), sql);
        // end guarded block
    }

    return true;
}

bool SQLiteConnection::_TransactionCmd(const char* sql)
{
    sqlite3_stmt* stmt = nullptr;

    int result;
    result = sqlite3_prepare_v2(mSqlite, sql, -1, &stmt, nullptr);
    if (result != SQLITE_OK)
    {
        sLog.outErrorDb("SQL: %s", sql);
        sLog.outErrorDb("SQL ERROR: %s", sqlite3_errmsg(mSqlite));
        return false;
    }
    result = sqlite3_step(stmt);
    if (result != SQLITE_DONE && result != SQLITE_OK)
    {
        sLog.outErrorDb("SQL: %s", sql);
        sLog.outErrorDb("SQL ERROR: %s", sqlite3_errmsg(mSqlite));
        sqlite3_finalize(stmt);
        return false;
    }
    sqlite3_finalize(stmt);
    DEBUG_FILTER_LOG(LOG_FILTER_SQL_TEXT, "SQL: %s", sql);
    return true;
}

bool SQLiteConnection::BeginTransaction()
{
    return _TransactionCmd("BEGIN");
}

bool SQLiteConnection::CommitTransaction()
{
    return _TransactionCmd("COMMIT");
}

bool SQLiteConnection::RollbackTransaction()
{
    return _TransactionCmd("ROLLBACK");
}

unsigned long SQLiteConnection::escape_string(char* to, const char* from, unsigned long length)
{
    if (!mSqlite || !to || !from || !length)
        return 0;
    std::string newFrom(from);
    std::string newTo;

    for (const char& c : newFrom)
    {
        switch (c)
        {
            [[unlikely]] case '\'': newTo += "''"; break;
            [[unlikely]] case '\\': newTo += "\\"; break;
            [[likely]]   default:   newTo += c;    break;
        }
    }
    strcpy(to, newTo.c_str());

    return newTo.length();
}

//////////////////////////////////////////////////////////////////////////
SqlPreparedStatement* SQLiteConnection::CreateStatement(const std::string& fmt)
{
    return new SqlitePreparedStatement(fmt, *this, mSqlite);
}

//////////////////////////////////////////////////////////////////////////
SqlitePreparedStatement::SqlitePreparedStatement(const std::string& fmt, SqlConnection& conn, sqlite3* mysql) : SqlPreparedStatement(fmt, conn),
    m_pSqliteConn(mysql), m_stmt(nullptr), m_pResult(nullptr)
{
}

SqlitePreparedStatement::~SqlitePreparedStatement()
{
    RemoveBinds();
}

bool SqlitePreparedStatement::prepare()
{
    if (isPrepared())
        return true;

    // remove old binds
    RemoveBinds();

    if (!m_stmt)
        m_stmt = new(sqlite3_stmt*);

    // Create statement object
    int result = sqlite3_prepare_v2(m_pSqliteConn, m_szFmt.c_str(), m_szFmt.length(), m_stmt, nullptr);
    if (result != SQLITE_OK) {
        sLog.outError("SQL: sqlite3_prepare_v2() failed: %s", sqlite3_errmsg(m_pSqliteConn));
        return false;
    }
    // Get the parameter count from the statement
    m_nParams = sqlite3_bind_parameter_count(*m_stmt);

    // Check if we have a statement which returns result sets
    if (sqlite3_stmt_readonly(*m_stmt) == 0) {
        // Our statement is a query
        m_bIsQuery = true;
        m_nColumns = sqlite3_column_count(*m_stmt);  // Get the number of columns in the result set
    }

    m_bPrepared = true;
    return true;
}

void SqlitePreparedStatement::bind(const SqlStmtParameters& holder)
{
    MANGOS_ASSERT(isPrepared());

    // verify if we bound all needed input parameters
    MANGOS_ASSERT(m_nParams == holder.boundParams());

    unsigned int nIndex = 0; // SQLite uses 1-based index for parameter binding
    SqlStmtParameters::ParameterContainer const& _args = holder.params();

    for (const auto& param : _args)
    {
        // Bind parameter
        addParam(nIndex, param);
        nIndex++;
    }
}

void SqlitePreparedStatement::addParam(unsigned int nIndex, const SqlStmtFieldData& data)
{
    MANGOS_ASSERT(nIndex < m_nParams);

    // SQLite uses different types and structures for binding parameters
    int result = SQLITE_OK;

    switch (data.type()) {
        case FIELD_BOOL:
            result = sqlite3_bind_int(*m_stmt, nIndex + 1, data.toBool());
            break;
        case FIELD_UI8:
            result = sqlite3_bind_int(*m_stmt, nIndex + 1, data.toUint8());
            break;
        case FIELD_UI16:
            result = sqlite3_bind_int(*m_stmt, nIndex + 1, data.toUint16());
            break;
        case FIELD_UI32:
            result = sqlite3_bind_int64(*m_stmt, nIndex + 1, data.toUint32());
            break;
        case FIELD_UI64:
            result = sqlite3_bind_int64(*m_stmt, nIndex + 1, data.toUint64());
            break;
        case FIELD_I8:
            result = sqlite3_bind_int(*m_stmt, nIndex + 1, data.toInt8());
            break;
        case FIELD_I16:
            result = sqlite3_bind_int(*m_stmt, nIndex + 1, data.toInt16());
            break;
        case FIELD_I32:
            result = sqlite3_bind_int(*m_stmt, nIndex + 1, data.toInt32());
            break;
        case FIELD_I64:
            result = sqlite3_bind_int64(*m_stmt, nIndex + 1, data.toInt64());
            break;
        case FIELD_FLOAT:
            result = sqlite3_bind_double(*m_stmt, nIndex + 1, data.toFloat());
            break;
        case FIELD_DOUBLE:
            result = sqlite3_bind_double(*m_stmt, nIndex + 1, data.toDouble());
            break;
        case FIELD_STRING:
            result = sqlite3_bind_text(*m_stmt, nIndex + 1, data.toStr(), -1, SQLITE_STATIC);
            break;
        case FIELD_NONE:
            result = sqlite3_bind_null(*m_stmt, nIndex + 1);
            break;
        // Handle other data types as needed

        default:
            MANGOS_ASSERT(false && "Unsupported parameter type");
    }

    if (result != SQLITE_OK) {
        // Handle the error, e.g., print an error message
        fprintf(stderr, "Error binding parameter at index %d: %s\n", nIndex, sqlite3_errmsg(m_pSqliteConn));
    }
}

void SqlitePreparedStatement::RemoveBinds()
{
    if (!m_stmt)
        return;

    // Finalize the prepared statement
    sqlite3_finalize(*m_stmt);
    *m_stmt = nullptr;

    m_bPrepared = false;
}

bool SqlitePreparedStatement::execute()
{
    if (!isPrepared())
        return false;

    int result = sqlite3_step(*m_stmt);

    if (result != SQLITE_DONE)
    {
        sLog.outErrorDb("SQL: cannot execute '%s'", m_szFmt.c_str());
        sLog.outErrorDb("SQL ERROR: %s", sqlite3_errmsg(m_pSqliteConn));
        sqlite3_reset(*m_stmt);
        sqlite3_clear_bindings(*m_stmt);
        return false;
    }

    // Reset the prepared statement to be executed again if needed
    sqlite3_reset(*m_stmt);
    sqlite3_clear_bindings(*m_stmt);

    return true;
}
#endif
