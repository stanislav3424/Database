#pragma once

#include <pqxx/pqxx>
#include <string>
#include "Loger.h"

struct Column;

using TEXT = std::string; 

class SQL_Control_Base
{
protected:
    std::unique_ptr<pqxx::connection> Connection = nullptr;

public:
    SQL_Control_Base();

    virtual ~SQL_Control_Base();

    bool Initialization(const TEXT& dbname, const TEXT& user, const TEXT& password, const TEXT& host = "localhost");

    bool ClearDatabase();

protected:

    bool IsValid();

    bool AddTable(const TEXT& Table, const std::vector<Column>& Columns);

    bool RemoveTable(const TEXT& Table);

    template <class... Args>
    bool AddLine(const std::pair<TEXT, TEXT>& TableAndPrimaryKey, TEXT& RETURN_PRIMARY_KEY,
                 const std::vector<TEXT>& Columns, const Args&... Values)
    {
        return ExecuteIfValid([&](pqxx::work& Work) {
            std::ostringstream Ostringstream;

            Ostringstream << "INSERT INTO " << TableAndPrimaryKey.first << " (";
            for (const auto& Column : Columns)
                Ostringstream << Column << ", ";
            std::string Query = Ostringstream.str();
            Query.erase(Query.size() - 2);
            Query += ") VALUES (";

            ((Query += WrapInQuotes(Values) + ", "), ...);
            Query.erase(Query.size() - 2);
            Query += ") RETURNING " + TableAndPrimaryKey.second + ";";

            pqxx::result Result = Work.exec(Query);
            if (Result.empty())
                throw std::runtime_error("Couldn't get PRIMARY_KEY");

            RETURN_PRIMARY_KEY = Result[0][0].as<TEXT>();
        });
    }

    template <class... Args>
    bool SetLine(const TEXT& Table, const TEXT& PRIMARY_KEY, const Args&... Values)
    {
        return ExecuteIfValid([&](pqxx::work& Work) {
            std::ostringstream Ostringstream;
            Ostringstream << "UPDATE " << Table << " SET ";

            size_t Index = 0;
            ((Ostringstream << "column" << ++Index << " = " << WrapInQuotes(Values) << ", "), ...);

            std::string Query = Ostringstream.str();
            if (Query.size() >= 2)
                Query.erase(Query.size() - 2);

            Ostringstream.str("");
            Ostringstream.clear();
            Ostringstream << Query << " WHERE id = " << WrapInQuotes(PRIMARY_KEY) << ";";

            Work.exec(Ostringstream.str());
        });
    }

    bool RemoveLine(const TEXT& Table, const TEXT& Key, const TEXT& Value);

    //bool FindLine(const TEXT& Table, const TEXT& RowName, const TEXT& Key);

    bool SetVariable(const TEXT& Table, const TEXT& KeyColumn, const TEXT& KeyValue, const TEXT& TargetColumn,
                     const TEXT& NewValue);

    //bool FindVariable();

    bool QueryRowsByConditions(const TEXT& Table, const std::vector<std::pair<TEXT, TEXT>>& Conditions,
                               std::vector<std::vector<TEXT>>& OutRows);

protected:
    template <class Type>
    std::string WrapInQuotes(const Type& value)
    {
        std::ostringstream Ostringstream;
        Ostringstream << "'" << value << "'";
        return Ostringstream.str();
    }

    bool ExecuteIfValid(std::function<void(pqxx::work&)> Action);
};


