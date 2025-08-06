#include "SQL_Control_Base.h"
#include <iostream>
#include "SQL_SubClass.h"

SQL_Control_Base::SQL_Control_Base() {}

SQL_Control_Base::~SQL_Control_Base() {}

bool SQL_Control_Base::Initialization(const std::string& dbname, const std::string& user, const std::string& password,
                                 const std::string& host)
{
    try
    {
        std::string StrConnection = "dbname=" + dbname + " user=" + user + " password=" + password + " host=" + host;
        Connection = std::make_unique<pqxx::connection>(StrConnection);
    }
    catch (const std::exception& exception)
    {
        LOG(ELogType::Error, exception.what());
        return false;
    }
    return IsValid();
}

bool SQL_Control_Base::ClearDatabase()
{
    return ExecuteIfValid([](pqxx::work& Work) {
        pqxx::result Tables = Work.exec("SELECT tablename FROM pg_tables WHERE schemaname = 'public';");
        for (const auto& Row : Tables)
        {
            const TEXT& TableName = Row[0].c_str();
            std::ostringstream Ostringstream;
            Ostringstream << "DROP TABLE IF EXISTS " << TableName << " CASCADE;";
            Work.exec(Ostringstream.str());
        }
    });
}

bool SQL_Control_Base::IsValid()
{
    if (!Connection)
    {
        LOG(ELogType::Error, "Connection is null");
        return false;
    }
    if (!Connection->is_open())
    {
        LOG(ELogType::Error, "Is not open connection");
        return false;
    }
    return true;
}

bool SQL_Control_Base::AddTable(const TEXT& Table, const std::vector<Column>& Columns)
{
    return ExecuteIfValid([&](pqxx::work& Work) {
        std::ostringstream Ostringstream;
        Ostringstream << "CREATE TABLE IF NOT EXISTS " << Table << " (";

        bool bIsFirst = true;
        for (const auto& Column : Columns)
        {
            if (!bIsFirst)
                Ostringstream << ", ";
            bIsFirst = false;

            Ostringstream << Column.Name << " " << ToSQLString(Column.Type);
            for (const auto& Flag : Column.Flags)
                Ostringstream << " " << ToSQLString(Flag);
        }

        Ostringstream << ");";
        Work.exec(Ostringstream.str());
    });
}

bool SQL_Control_Base::RemoveTable(const TEXT& Table)
{
    return ExecuteIfValid([&](pqxx::work& Work) {
        std::ostringstream Ostringstream;
        Ostringstream << "DROP TABLE IF EXISTS " << Table << ";";
        Work.exec(Ostringstream.str());
    });
}

bool SQL_Control_Base::RemoveLine(const TEXT& Table, const TEXT& Key, const TEXT& Value)
{
    return ExecuteIfValid([&](pqxx::work& Work) {
        std::ostringstream Ostringstream;
        Ostringstream << "DELETE FROM " << Table;
        Ostringstream << " WHERE " << Key << " = " << WrapInQuotes(Value);
        TEXT Query = Ostringstream.str();
        Work.exec(Query);
    });
}

//bool SQL_Control_Base::FindLine(const TEXT& Table, const TEXT& RowName, const TEXT& Key)
//{
//    return ExecuteIfValid([&](pqxx::work& Work) {
//        std::ostringstream Ostringstream;
//        Ostringstream << "SELECT * FROM " << Table;
//        Ostringstream << " WHERE " << RowName << " = " << WrapInQuotes(Key);
//        TEXT Query = Ostringstream.str();
//        pqxx::result Result = Work.exec(Query);
//        for (const auto& Row : Result)
//        {
//            for (const auto& Field : Row)
//                std::cout << Field.c_str() << " ";
//            std::cout << std::endl;
//        }
//    });
//}

bool SQL_Control_Base::SetVariable(const TEXT& Table, const TEXT& KeyColumn, const TEXT& KeyValue,
                                   const TEXT& TargetColumn, const TEXT& NewValue)
{
    return ExecuteIfValid([&](pqxx::work& Work) {
        std::ostringstream Ostringstream;
        Ostringstream << "UPDATE " << Table << " SET " << TargetColumn << " = " << WrapInQuotes(NewValue) << " WHERE "
                      << KeyColumn << " = " << WrapInQuotes(KeyValue) << ";";
        Work.exec(Ostringstream.str());
    });
}

bool SQL_Control_Base::QueryRowsByConditions(const TEXT& Table, const std::vector<std::pair<TEXT, TEXT>>& Conditions,
                                             std::vector<std::vector<TEXT>>& OutRows)
{
    OutRows.clear();

    return ExecuteIfValid([&](pqxx::work& Work) {
        std::ostringstream Ostringstream;
        Ostringstream << "SELECT * FROM " << Table;

        if (!Conditions.empty())
        {
            Ostringstream << " WHERE ";
            bool bFirst = true;
            for (const auto& [Column, Value] : Conditions)
            {
                if (!bFirst)
                    Ostringstream << " AND ";
                bFirst = false;
                Ostringstream << Column << " = " << WrapInQuotes(Value);
            }
        }

        Ostringstream << ";";
        pqxx::result Result = Work.exec(Ostringstream.str());

        for (const auto& Row : Result)
        {
            std::vector<TEXT> RowData;
            for (const auto& Field : Row)
                RowData.push_back(Field.c_str());
            OutRows.push_back(std::move(RowData));
        }
    });
}


bool SQL_Control_Base::ExecuteIfValid(std::function<void(pqxx::work&)> Function)
{
    if (!IsValid())
        return false;

    try
    {
        pqxx::work Work(*Connection);
        Function(Work);
        Work.commit();
        return true;
    }
    catch (const std::exception& Exception)
    {
        LOG(ELogType::Error, Exception.what());
        return false;
    }
}