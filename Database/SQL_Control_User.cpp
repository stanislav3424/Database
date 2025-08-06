#include "SQL_Control_User.h"
#include "SQL_SubClass.h"
#include "Loger.h"

bool SQL_Control_User::CreateTables()
{
    std::vector<Column> StructClientsTable = {{Client_id, SQLType::SERIAL, {SQLFlag::PRIMARY_KEY}},
                                        {First_name, SQLType::TEXT, {SQLFlag::NOT_NULL}},
                                        {Last_name, SQLType::TEXT, {SQLFlag::NOT_NULL}},
                                        {Email, SQLType::TEXT, {SQLFlag::UNIQUE}}};

    std::vector<Column> StructPhonesTable = {{Phone_ID, SQLType::SERIAL, {SQLFlag::PRIMARY_KEY}},
                                       {Client_id, SQLType::INTEGER, {SQLFlag::NOT_NULL}},
                                       {Phone_Number, SQLType::TEXT, {}}};

    if (!AddTable(ClientsTable, StructClientsTable))
        return false;

    if (!AddTable(PhonesTable, StructPhonesTable))
        return false;

    try
    {
        pqxx::work Work(*Connection);
        Work.exec("ALTER TABLE phones ADD FOREIGN KEY (client_id) REFERENCES clients(client_id) ON DELETE CASCADE;");
        Work.commit();
    }
    catch (const std::exception& Exception)
    {
        LOG(ELogType::Error, Exception.what());
        return false;
    }

    return true;
}

bool SQL_Control_User::AddClient(const TEXT& FirstName, const TEXT& LastName, const TEXT& Email,
                                 const std::vector<int>& Phones)
{
    TEXT ClientID;
    TEXT PhoneID;
    std::pair<TEXT, TEXT> clientsTable = {"clients", "client_id"};
    std::vector<TEXT> clientColumns = {"first_name", "last_name", "email"};

    if (!AddLine(clientsTable, ClientID, clientColumns, FirstName, LastName, Email))
        return false;

    std::pair<TEXT, TEXT> phonesTable = {"phones", "phone_id"};
    std::vector<TEXT> phoneColumns = {"client_id", "phone_number"};

    for (int Phone : Phones)
        if (!AddLine(phonesTable, PhoneID, phoneColumns, ClientID, std::to_string(Phone)))
            return false;
}

bool SQL_Control_User::AddPhoneToClient(int ClientId, int PhoneNumber)
{
    TEXT ID;
    std::pair<TEXT, TEXT> phonesTable = {"phones", "phone_id"};
    std::vector<TEXT> phoneColumns = {"client_id", "phone_number"};
    return AddLine(phonesTable, ID, phoneColumns, std::to_string(ClientId), std::to_string(PhoneNumber));
}

bool SQL_Control_User::UpdateDataClient(int ClientId, const TEXT& TargetNameValue, const TEXT& SetValue)
{
    return SetVariable(ClientsTable, Client_id, std::to_string(ClientId), TargetNameValue, SetValue);
}

bool SQL_Control_User::RemovePhone(int PhoneId) { return RemoveLine(PhonesTable, Phone_ID, std::to_string(PhoneId)); }

bool SQL_Control_User::RemoveClient(int ClientId) {return RemoveLine(ClientsTable, Client_id, std::to_string(ClientId)); }

bool SQL_Control_User::FindClient(std::vector<int>& ReturnClientsId, std::vector<std::pair<TEXT, TEXT>>& Keys)
{
    ReturnClientsId.clear();

    std::vector<std::vector<TEXT>> Rows;
    if (!QueryRowsByConditions(ClientsTable, Keys, Rows))
        return false;

    for (const auto& Row : Rows)
        if (!Row.empty())
        {
            const TEXT& IdStr = Row[0];
            if (std::all_of(IdStr.begin(), IdStr.end(), ::isdigit))
                ReturnClientsId.push_back(std::stoi(IdStr));
            else
            {
                LOG(ELogType::Error, "Invalid client_id format: " + IdStr);
                return false;
            }
        }

    return true;
}

bool SQL_Control_User::GetClientPhones(int ClientId, std::vector<int>& OutPhones)
{
    OutPhones.clear();
    std::vector<std::pair<TEXT, TEXT>> Condition = {{Client_id, std::to_string(ClientId)}};
    std::vector<std::vector<TEXT>> Rows;
    if (!QueryRowsByConditions(PhonesTable, Condition, Rows))
        return false;

    for (const auto& Row : Rows)
    {
        if (Row.size() < 3)
            continue;
        try
        {
            OutPhones.push_back(std::stoi(Row[2]));
        }
        catch (...)
        {
            LOG(ELogType::Error, "Invalid phone number: " + Row[2]);
            return false;
        }
    }
    return true;
}