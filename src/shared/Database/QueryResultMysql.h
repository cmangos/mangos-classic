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
#ifndef DO_SQLITE

#if !defined(QUERYRESULTMYSQL_H)
#define QUERYRESULTMYSQL_H

#include "Common.h"
#include "Database/QueryResult.h"

#include <string>
#include <vector>

// The rows of a query as text, each value ended by a 0. The strings given by the fields stay valid until the result is
// deleted or its last row is passed.
struct MySQLRows
{
    static constexpr size_t NULL_VALUE = size_t(-1);

    std::vector<std::string> names;
    std::vector<Field::DataTypes> types;
    std::string values;
    std::vector<size_t> offsets;                            // of each value in values, row after row
    uint64 rowCount = 0;
};

class QueryResultMysql : public QueryResult
{
    public:
        explicit QueryResultMysql(MySQLRows&& rows);
        ~QueryResultMysql();

        bool NextRow() override;

        std::vector<std::string> const& GetNames() const { return m_rows.names; }

    private:
        void EndQuery();

        MySQLRows m_rows;
        uint64 m_nextRow;
};
#endif
#endif
#endif
