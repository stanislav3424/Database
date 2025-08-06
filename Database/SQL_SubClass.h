#pragma once

#include <string>
#include <vector>

enum class SQLFlag
{
    PRIMARY_KEY,
    NOT_NULL,
    UNIQUE,
    FOREIGN_KEY,
    AUTO_INCREMENT
};

inline std::string ToSQLString(SQLFlag flag)
{
    switch (flag)
    {
    case SQLFlag::PRIMARY_KEY:
        return "PRIMARY KEY";
    case SQLFlag::NOT_NULL:
        return "NOT NULL";
    case SQLFlag::UNIQUE:
        return "UNIQUE";
    case SQLFlag::FOREIGN_KEY:
        return "FOREIGN KEY";
    case SQLFlag::AUTO_INCREMENT:
        return "AUTOINCREMENT";
    default:
        return "";
    }
}

enum class SQLType
{
    INTEGER,
    TEXT,
    REAL,
    BOOLEAN,
    DATE,
    SERIAL
};

inline std::string ToSQLString(SQLType type)
{
    switch (type)
    {
    case SQLType::INTEGER:
        return "INTEGER";
    case SQLType::TEXT:
        return "TEXT";
    case SQLType::REAL:
        return "REAL";
    case SQLType::BOOLEAN:
        return "BOOLEAN";
    case SQLType::DATE:
        return "DATE";
    case SQLType::SERIAL:
        return "SERIAL";
    default:
        return "TEXT";
    }
}

struct Column
{
    std::string Name;
    SQLType Type;
    std::vector<SQLFlag> Flags;
};