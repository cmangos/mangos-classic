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

#ifndef DO_POSTGRESQL

#include "DatabaseEnv.h"
#include "DatabaseMysql.h"
#include "QueryResultMysql.h"
#include "Util/Timer.h"
#include "Util/Util.h"

#include <boost/asio/connect.hpp>
#include <boost/asio/io_context.hpp>
#include <boost/asio/ip/tcp.hpp>
#include <boost/asio/ssl/context.hpp>
#include <boost/mysql.hpp>
#include <boost/version.hpp>

#include <cstdio>
#include <cstdlib>

// mysql::connection does not know that a UNIX socket is a secure channel, and the default authentication of MySQL 8 depends on
// it: any_connection does. It is not used over TCP, where it does not give access to the options of the socket.
#if BOOST_VERSION >= 108700
#define MYSQL_ANY_CONNECTION
#endif

namespace mysql = boost::mysql;
namespace asio = boost::asio;

namespace
{
    // utf8_general_ci, the collation of the utf8 character set asked for in SetupSession
    constexpr uint16 CONNECTION_COLLATION = 33;

    Field::DataTypes ConvertNativeType(mysql::column_type type)
    {
        switch (type)
        {
            case mysql::column_type::tinyint:
            case mysql::column_type::smallint:
            case mysql::column_type::mediumint:
            case mysql::column_type::int_:
            case mysql::column_type::bigint:
            case mysql::column_type::bit:
                return Field::DB_TYPE_INTEGER;
            case mysql::column_type::float_:
            case mysql::column_type::double_:
            case mysql::column_type::decimal:
                return Field::DB_TYPE_FLOAT;
            case mysql::column_type::unknown:
                return Field::DB_TYPE_UNKNOWN;
            default:
                return Field::DB_TYPE_STRING;
        }
    }

    template<typename... Args>
    void AppendFormat(std::string& out, char const* format, Args... args)
    {
        char buffer[64];
        int const length = snprintf(buffer, sizeof(buffer), format, args...);
        if (length > 0)
            out.append(buffer, std::min(size_t(length), sizeof(buffer) - 1));
    }

    void AppendMicroseconds(std::string& out, uint32 microseconds, uint32 decimals)
    {
        if (!decimals)
            return;

        char buffer[16];
        snprintf(buffer, sizeof(buffer), ".%06u", microseconds);
        out.append(buffer, 1 + std::min(decimals, uint32(6)));
    }

    // Writes a value the way the server writes it in the result of a text query
    void AppendValue(std::string& out, mysql::field_view value, mysql::metadata const& column)
    {
        switch (value.kind())
        {
            case mysql::field_kind::null:
                break;
            case mysql::field_kind::int64:
                out += std::to_string(value.get_int64());
                break;
            case mysql::field_kind::uint64:
            {
                std::string const digits = std::to_string(value.get_uint64());
                // a YEAR and a ZEROFILL column are filled with zeros up to their width
                size_t const width = column.type() == mysql::column_type::year ? 4 : column.is_zerofill() ? column.column_length() : 0;
                if (digits.size() < width)
                    out.append(width - digits.size(), '0');
                out += digits;
                break;
            }
            case mysql::field_kind::string:
                out.append(value.get_string().data(), value.get_string().size());
                break;
            case mysql::field_kind::blob:
                out.append(reinterpret_cast<char const*>(value.get_blob().data()), value.get_blob().size());
                break;
            case mysql::field_kind::float_:
                AppendFormat(out, "%.6g", double(value.get_float()));   // the server sends 6 digits for a FLOAT
                break;
            case mysql::field_kind::double_:
            {
                // 15 digits, or 17 when they are needed to read back the same number
                char buffer[32];
                snprintf(buffer, sizeof(buffer), "%.15g", value.get_double());
                if (atof(buffer) != value.get_double())
                    snprintf(buffer, sizeof(buffer), "%.17g", value.get_double());
                out += buffer;
                break;
            }
            case mysql::field_kind::date:
            {
                mysql::date const date = value.get_date();
                AppendFormat(out, "%04u-%02u-%02u", uint32(date.year()), uint32(date.month()), uint32(date.day()));
                break;
            }
            case mysql::field_kind::datetime:
            {
                mysql::datetime const time = value.get_datetime();
                AppendFormat(out, "%04u-%02u-%02u %02u:%02u:%02u", uint32(time.year()), uint32(time.month()), uint32(time.day()),
                             uint32(time.hour()), uint32(time.minute()), uint32(time.second()));
                AppendMicroseconds(out, time.microsecond(), column.decimals());
                break;
            }
            case mysql::field_kind::time:
            {
                int64 microseconds = value.get_time().count();
                if (microseconds < 0)
                {
                    out.push_back('-');
                    microseconds = -microseconds;
                }
                int64 const seconds = microseconds / 1000000;
                AppendFormat(out, "%02u:%02u:%02u", uint32(seconds / 3600), uint32(seconds / 60 % 60), uint32(seconds % 60));
                AppendMicroseconds(out, uint32(microseconds % 1000000), column.decimals());
                break;
            }
        }
    }

    template<int Name>
    void SetTcpOption(asio::ip::tcp::socket::lowest_layer_type& socket, int value)
    {
        boost::system::error_code ignored;
        socket.set_option(asio::detail::socket_option::integer<IPPROTO_TCP, Name>(value), ignored);
    }

    // Reports a server that no longer answers, such as a cut network, after about a minute instead of hours. The system
    // of the server answers for it during a long query, which is not concerned.
    void SetDeadPeerDetection(asio::ip::tcp::socket::lowest_layer_type& socket)
    {
        boost::system::error_code ignored;
        socket.set_option(asio::socket_base::keep_alive(true), ignored);
#if defined(TCP_KEEPIDLE)
        SetTcpOption<TCP_KEEPIDLE>(socket, 30);
#elif defined(TCP_KEEPALIVE)
        SetTcpOption<TCP_KEEPALIVE>(socket, 30);
#endif
#ifdef TCP_KEEPINTVL
        SetTcpOption<TCP_KEEPINTVL>(socket, 10);
#endif
#ifdef TCP_KEEPCNT
        SetTcpOption<TCP_KEEPCNT>(socket, 3);
#endif
#ifdef TCP_USER_TIMEOUT
        SetTcpOption<TCP_USER_TIMEOUT>(socket, 60000);      // a request sent but never acknowledged
#endif
    }

    mysql::field_view ToFieldView(SqlStmtFieldData const& data)
    {
        switch (data.type())
        {
            case FIELD_BOOL:    return mysql::field_view(uint32(data.toBool()));
            case FIELD_UI8:     return mysql::field_view(data.toUint8());
            case FIELD_UI16:    return mysql::field_view(data.toUint16());
            case FIELD_UI32:    return mysql::field_view(data.toUint32());
            case FIELD_UI64:    return mysql::field_view(data.toUint64());
            case FIELD_I8:      return mysql::field_view(data.toInt8());
            case FIELD_I16:     return mysql::field_view(data.toInt16());
            case FIELD_I32:     return mysql::field_view(data.toInt32());
            case FIELD_I64:     return mysql::field_view(data.toInt64());
            case FIELD_FLOAT:   return mysql::field_view(data.toFloat());
            case FIELD_DOUBLE:  return mysql::field_view(data.toDouble());
            case FIELD_STRING:  return mysql::field_view(mysql::string_view(data.toStr(), data.size()));
            case FIELD_NONE:    break;
        }
        return mysql::field_view();                         // NULL
    }
}

class MySQLClient
{
    public:
        virtual ~MySQLClient() {}

        // each one returns false on an error, described by GetError()
        virtual bool Query(char const* sql, MySQLRows* rows) = 0;
        virtual bool Prepare(std::string const& sql, mysql::statement& statement) = 0;
        virtual bool Execute(mysql::statement const& statement, std::vector<mysql::field_view> const& params) = 0;

        std::string GetError() const
        {
            std::string error = m_error.message();
            mysql::string_view const details = m_diagnostics.server_message();
            if (!details.empty())
                error.append(": ").append(details.data(), details.size());
            return error;
        }

        // Why the connection was not made
        std::string GetConnectError() const
        {
            // the two errors that the greeting of an old server gives
            if (m_error == mysql::client_errc::server_unsupported || m_error == mysql::client_errc::incomplete_message)
                return "the server is probably too old, MySQL 5.7 or MariaDB 10.2 is needed at least (" + GetError() + ")";
            return GetError();
        }

        // Nothing is saved on the way out: no destructor and no exit handler runs
        [[noreturn]] void Stop(char const* reason) const
        {
            sLog.outError("Database failure, the server stops now, %s: %s", reason, GetError().c_str());
            abort();
        }

    protected:
        // Returns whether the last operation succeeded. The process stops when the connection is lost, which is any error that
        // is not an answer of the server, and when a write is lost to another one: the server would go on with characters
        // that are not the saved ones. The other refused queries are only reported, they can come from what a player typed.
        bool CheckResult() const
        {
            if (!m_error)
                return true;

            if (m_error.category() != mysql::get_common_server_category() && m_error.category() != mysql::get_mysql_server_category() &&
                m_error.category() != mysql::get_mariadb_server_category())
                Stop("the connection to the MySQL server is lost");

            if (m_error == mysql::common_server_errc::er_lock_deadlock || m_error == mysql::common_server_errc::er_lock_wait_timeout ||
                m_error == mysql::common_server_errc::er_checkread)
                Stop("another client of the MySQL server holds the rows to write");

            return false;
        }

        mysql::error_code m_error;
        mysql::diagnostics m_diagnostics;
};

namespace
{
    // One connection, used by one thread at a time. Connection is the Boost.MySQL connection over TCP or a UNIX socket.
    template<typename Connection>
    class MySQLClientImpl : public MySQLClient
    {
        public:
            template<typename... Args>
            explicit MySQLClientImpl(Args&... args) : m_connection(m_context, args...) {}

            ~MySQLClientImpl()
            {
                if (m_connected)
                    m_connection.close(m_error, m_diagnostics);
            }

            // connectStream opens the transport and returns its error
            template<typename ConnectStream>
            bool Connect(mysql::handshake_params const& params, ConnectStream&& connectStream)
            {
                m_error = connectStream(m_context, m_connection.stream());
                if (!m_error)
                    m_connection.handshake(params, m_error, m_diagnostics);

                return AfterConnect();
            }

#ifdef MYSQL_ANY_CONNECTION
            // The library opens the transport itself
            bool Connect(mysql::connect_params const& params)
            {
                m_connection.connect(params, m_error, m_diagnostics);
                return AfterConnect();
            }
#endif

            bool Query(char const* sql, MySQLRows* rows) override
            {
                return Run(mysql::string_view(sql), rows);
            }

            bool Prepare(std::string const& sql, mysql::statement& statement) override
            {
                statement = m_connection.prepare_statement(sql, m_error, m_diagnostics);
                return CheckResult();
            }

            bool Execute(mysql::statement const& statement, std::vector<mysql::field_view> const& params) override
            {
                return Run(statement.bind(params.begin(), params.end()), nullptr);
            }

        private:
            bool AfterConnect()
            {
                m_connected = !m_error;
                m_connection.set_meta_mode(mysql::metadata_mode::full);     // the names of the columns, for QueryNamed
                return m_connected;
            }

            // The answer is always read to its end, the connection could not be used again otherwise
            template<typename Request>
            bool Run(Request const& request, MySQLRows* rows)
            {
                mysql::execution_state state;
                m_connection.start_execution(request, state, m_error, m_diagnostics);
                if (!CheckResult())
                    return false;

                if (rows)
                {
                    for (mysql::metadata const& column : state.meta())
                    {
                        rows->names.emplace_back(column.column_name());
                        rows->types.push_back(ConvertNativeType(column.type()));
                    }
                }

                while (!state.complete())
                {
                    if (state.should_read_head())
                    {
                        // only the rows of the first result are kept
                        rows = nullptr;
                        m_connection.read_resultset_head(state, m_error, m_diagnostics);
                        if (!CheckResult())
                            return false;
                        continue;
                    }

                    mysql::rows_view const batch = m_connection.read_some_rows(state, m_error, m_diagnostics);
                    if (!CheckResult())
                        return false;

                    if (rows)
                        Store(batch, state.meta(), *rows);
                }
                return true;
            }

            static void Store(mysql::rows_view batch, mysql::metadata_collection_view columns, MySQLRows& rows)
            {
                for (mysql::row_view row : batch)
                {
                    for (size_t i = 0; i < row.size(); ++i)
                    {
                        if (row[i].is_null())
                        {
                            rows.offsets.push_back(MySQLRows::NULL_VALUE);
                            continue;
                        }

                        rows.offsets.push_back(rows.values.size());
                        AppendValue(rows.values, row[i], columns[i]);
                        rows.values.push_back('\0');
                    }
                    ++rows.rowCount;
                }
            }

            asio::io_context m_context;
            Connection m_connection;
            bool m_connected = false;
    };

    struct MySQLTcpClient : MySQLClientImpl<mysql::tcp_ssl_connection>
    {
        explicit MySQLTcpClient(std::unique_ptr<asio::ssl::context>&& ssl) : MySQLClientImpl(*ssl), m_ssl(std::move(ssl)) {}

        std::unique_ptr<asio::ssl::context> m_ssl;
    };
}

//////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////
MySQLConnection::MySQLConnection(Database& db) : SqlConnection(db)
{
}

MySQLConnection::~MySQLConnection()
{
    FreePreparedStatements();
}

bool MySQLConnection::Initialize(const char* infoString)
{
    Tokens tokens = StrSplit(infoString, ";");
    tokens.resize(5);

    std::string const& host = tokens[0];
    std::string const& portOrSocket = tokens[1];
    std::string const& user = tokens[2];
    std::string const& password = tokens[3];
    std::string const& database = tokens[4];

    // TLS is used when the server offers it, its certificate is not verified
    mysql::handshake_params const params(user, password, database, CONNECTION_COLLATION, mysql::ssl_mode::enable);

    std::string error;
    if (host == ".")                                        // UNIX socket
    {
#ifdef BOOST_ASIO_HAS_LOCAL_SOCKETS
#ifdef MYSQL_ANY_CONNECTION
        mysql::connect_params socketParams;
        socketParams.server_address.emplace_unix_path(portOrSocket);
        socketParams.username = user;
        socketParams.password = password;
        socketParams.database = database;
        socketParams.connection_collation = CONNECTION_COLLATION;

        auto client = std::make_unique<MySQLClientImpl<mysql::any_connection>>();
        bool const connected = client->Connect(socketParams);
#else
        auto client = std::make_unique<MySQLClientImpl<mysql::unix_connection>>();
        bool const connected = client->Connect(params, [&](asio::io_context&, asio::local::stream_protocol::socket& socket)
        {
            boost::system::error_code ec;
            socket.connect(asio::local::stream_protocol::endpoint(portOrSocket), ec);
            return ec;
        });
#endif
        if (!connected)
            error = client->GetConnectError();
        else
            m_client = std::move(client);
#else
        error = "sockets and named pipes are not supported on this system, use a host name and a port";
#endif
    }
    else
    {
        auto client = std::make_unique<MySQLTcpClient>(std::make_unique<asio::ssl::context>(asio::ssl::context::tls_client));
        bool const connected = client->Connect(params, [&](asio::io_context& context, auto& stream)
        {
            boost::system::error_code ec;
            asio::ip::tcp::resolver resolver(context);
            auto const endpoints = resolver.resolve(host, portOrSocket, ec);
            if (ec)
                return ec;

            asio::connect(stream.lowest_layer(), endpoints, ec);
            if (ec)
                return ec;

            boost::system::error_code ignored;
            stream.lowest_layer().set_option(asio::ip::tcp::no_delay(true), ignored);
            SetDeadPeerDetection(stream.lowest_layer());
            return ec;
        });
        if (!connected)
            error = client->GetConnectError();
        else
            m_client = std::move(client);
    }

    if (!m_client)
    {
        sLog.outError("Could not connect to MySQL database at %s: %s\n", host.c_str(), error.c_str());
        return false;
    }

    DETAIL_LOG("Connected to MySQL database %s@%s:%s/%s", user.c_str(), host.c_str(), portOrSocket.c_str(), database.c_str());
    return SetupSession();
}

bool MySQLConnection::SetupSession()
{
    // The transactions are explicit, everything else is committed at once
    // set connection properties to UTF8 to properly handle locales for different
    // server configs - core sends data in UTF8, so MySQL must expect UTF8 too
    if (!Execute("SET autocommit = 1") || !Execute("SET NAMES `utf8`") || !Execute("SET CHARACTER SET `utf8`"))
        return false;

    std::unique_ptr<QueryResult> result = Query("SELECT VERSION(), @@SESSION.sql_mode");
    if (!result)
        return false;

    sLog.outString("MySQL server ver: %s ", (*result)[0].GetString());

    // escape_string escapes with backslashes, the server has to read them as such
    std::string modes;
    for (std::string const& mode : StrSplit((*result)[1].GetCppString(), ","))
        if (mode != "NO_BACKSLASH_ESCAPES")
            modes += (modes.empty() ? "" : ",") + mode;

    if (modes == (*result)[1].GetCppString())
        return true;
    return Execute(("SET SESSION sql_mode = '" + modes + "'").c_str());
}

std::unique_ptr<QueryResult> MySQLConnection::Query(const char* sql)
{
    if (!m_client)
        return nullptr;

    uint32 _s = WorldTimer::getMSTime();

    MySQLRows rows;
    if (!m_client->Query(sql, &rows))
    {
        sLog.outErrorDb("SQL: %s", sql);
        sLog.outErrorDb("query ERROR: %s", m_client->GetError().c_str());
        return nullptr;
    }
    DEBUG_FILTER_LOG(LOG_FILTER_SQL_TEXT, "[%u ms] SQL: %s", WorldTimer::getMSTimeDiff(_s, WorldTimer::getMSTime()), sql);

    if (!rows.rowCount)
        return nullptr;

    auto queryResult = std::make_unique<QueryResultMysql>(std::move(rows));
    queryResult->NextRow();
    return queryResult;
}

QueryNamedResult* MySQLConnection::QueryNamed(const char* sql)
{
    std::unique_ptr<QueryResult> result = Query(sql);
    if (!result)
        return nullptr;

    QueryFieldNames names = static_cast<QueryResultMysql&>(*result).GetNames();
    return new QueryNamedResult(result.release(), names);
}

bool MySQLConnection::Execute(const char* sql)
{
    if (!m_client)
        return false;

    uint32 _s = WorldTimer::getMSTime();

    if (!m_client->Query(sql, nullptr))
    {
        sLog.outErrorDb("SQL: %s", sql);
        sLog.outErrorDb("SQL ERROR: %s", m_client->GetError().c_str());
        return false;
    }
    DEBUG_FILTER_LOG(LOG_FILTER_SQL_TEXT, "[%u ms] SQL: %s", WorldTimer::getMSTimeDiff(_s, WorldTimer::getMSTime()), sql);
    return true;
}

bool MySQLConnection::_TransactionCmd(const char* sql)
{
    if (!m_client)
        return false;

    // without its START TRANSACTION or its COMMIT a transaction is not one, or is lost
    if (!m_client->Query(sql, nullptr))
        m_client->Stop(sql);

    DEBUG_FILTER_LOG(LOG_FILTER_SQL_TEXT, "SQL: %s", sql);
    return true;
}

bool MySQLConnection::BeginTransaction()
{
    return _TransactionCmd("START TRANSACTION");
}

bool MySQLConnection::CommitTransaction()
{
    return _TransactionCmd("COMMIT");
}

bool MySQLConnection::RollbackTransaction()
{
    return _TransactionCmd("ROLLBACK");
}

// Every byte of a multi-byte UTF-8 character is above 0x7F, so the escaped bytes are always whole characters
unsigned long MySQLConnection::escape_string(char* to, const char* from, unsigned long length)
{
    if (!to || !from || !length)
        return 0;

    char* out = to;
    for (unsigned long i = 0; i < length; ++i)
    {
        char escaped = 0;
        switch (from[i])
        {
            case '\0':   escaped = '0';  break;
            case '\n':   escaped = 'n';  break;
            case '\r':   escaped = 'r';  break;
            case '\x1A': escaped = 'Z';  break;
            case '\\':
            case '\'':
            case '"':    escaped = from[i]; break;
            default:     break;
        }

        if (escaped)
            *out++ = '\\';
        *out++ = escaped ? escaped : from[i];
    }
    *out = '\0';
    return out - to;
}

//////////////////////////////////////////////////////////////////////////
SqlPreparedStatement* MySQLConnection::CreateStatement(const std::string& fmt)
{
    return new MySqlPreparedStatement(fmt, *this, *m_client);
}

//////////////////////////////////////////////////////////////////////////
struct MySqlPreparedStatement::Data
{
    mysql::statement statement;
    std::vector<mysql::field_view> params;                  // views of the parameters given to bind
};

MySqlPreparedStatement::MySqlPreparedStatement(const std::string& fmt, SqlConnection& conn, MySQLClient& client) :
    SqlPreparedStatement(fmt, conn), m_client(client), m_data(std::make_unique<Data>())
{
}

// the server frees the statements of a connection when it closes
MySqlPreparedStatement::~MySqlPreparedStatement()
{
}

bool MySqlPreparedStatement::prepare()
{
    if (isPrepared())
        return true;

    if (!m_client.Prepare(m_szFmt, m_data->statement))
    {
        sLog.outError("SQL: cannot prepare '%s'", m_szFmt.c_str());
        sLog.outError("SQL ERROR: %s", m_client.GetError().c_str());
        return false;
    }

    m_nParams = m_data->statement.num_params();
    m_bIsQuery = strnicmp(m_szFmt.c_str(), "select", 6) == 0;
    m_bPrepared = true;
    return true;
}

void MySqlPreparedStatement::bind(const SqlStmtParameters& holder)
{
    // verify if we bound all needed input parameters
    if (!isPrepared() || m_nParams != holder.boundParams())
    {
        MANGOS_ASSERT(false);
        return;
    }

    m_data->params.clear();
    for (SqlStmtFieldData const& data : holder.params())
        m_data->params.push_back(ToFieldView(data));
}

bool MySqlPreparedStatement::execute()
{
    if (!isPrepared())
        return false;

    if (!m_client.Execute(m_data->statement, m_data->params))
    {
        sLog.outError("SQL: cannot execute '%s'", m_szFmt.c_str());
        sLog.outError("SQL ERROR: %s", m_client.GetError().c_str());
        return false;
    }

    return true;
}

#endif
