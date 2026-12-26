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
#include "QueryResultMysql.h"

QueryResultMysql::QueryResultMysql(MySQLRows&& rows) :
    QueryResult(rows.rowCount, uint32(rows.types.size())), m_rows(std::move(rows)), m_nextRow(0)
{
    mCurrentRow = new Field[mFieldCount];
    for (uint32 i = 0; i < mFieldCount; ++i)
        mCurrentRow[i].SetType(m_rows.types[i]);
}

QueryResultMysql::~QueryResultMysql()
{
    EndQuery();
}

bool QueryResultMysql::NextRow()
{
    if (!mCurrentRow)
        return false;

    if (m_nextRow >= mRowCount)
    {
        EndQuery();
        return false;
    }

    size_t const firstValue = size_t(m_nextRow) * mFieldCount;
    for (uint32 i = 0; i < mFieldCount; ++i)
    {
        size_t const offset = m_rows.offsets[firstValue + i];
        mCurrentRow[i].SetValue(offset == MySQLRows::NULL_VALUE ? nullptr : m_rows.values.c_str() + offset);
    }

    ++m_nextRow;
    return true;
}

void QueryResultMysql::EndQuery()
{
    delete[] mCurrentRow;
    mCurrentRow = nullptr;
}

#endif
