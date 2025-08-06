#pragma once

#include "SQL_Control_User.h"
#include "SQL_Control_Base.h"
#include "Loger.h"

static const std::string DB_Name = "Test";
static const std::string User = "postgres";
static const std::string Password = "147852369";
static const std::string Host = "localhost";

class Tests
{
public:
    virtual ~Tests() {}

    static void Test_SQL_Control_Base() {}

    static void Test_SQL_Control_User()
    {
        SQL_Control_User Test_SQL_Control_User;
        if (!Test_SQL_Control_User.Initialization(DB_Name, User, Password))
        {
            LOG(ELogType::Test, "Failed to initialize database connection");
            return;
        }

        if (!Test_SQL_Control_User.ClearDatabase())
        {
            LOG(ELogType::Test, "Failed to clear database");
            return;
        }

        if (!Test_SQL_Control_User.CreateTables())
        {
            LOG(ELogType::Test, "Tables have not been created");
            return;
        }

        std::vector<int> TestPhones = {123456789, 987654321};
        if (!Test_SQL_Control_User.AddClient("TestName1", "TestName2", "TestName1@testmail.com", TestPhones))
        {
            LOG(ELogType::Test, "Failed to add client");
            return;
        }

        std::vector<std::pair<TEXT, TEXT>> SearchByEmail = {{Test_SQL_Control_User.Email, "TestName1@testmail.com"}};
        std::vector<int> FoundClients;

        if (!Test_SQL_Control_User.FindClient(FoundClients, SearchByEmail))
        {
            LOG(ELogType::Test, "Failed to find client by email after adding");
            return;
        }

        if (FoundClients.empty())
        {
            LOG(ELogType::Test, "Client not found by email after adding");
            return;
        }

        int ClientID = FoundClients[0];
        std::vector<int> ClientPhones;

        if (!Test_SQL_Control_User.GetClientPhones(ClientID, ClientPhones))
        {
            LOG(ELogType::Test, "Failed to get client phones");
            return;
        }

        if (ClientPhones.size() != TestPhones.size())
        {
            LOG(ELogType::Test, "Phone count mismatch. Expected: " + std::to_string(TestPhones.size()) +
                                    ", got: " + std::to_string(ClientPhones.size()));
            return;
        }

        int NewPhone = 555555555;

        if (!Test_SQL_Control_User.AddPhoneToClient(ClientID, NewPhone))
        {
            LOG(ELogType::Test, "Failed to add phone to client");
            return;
        }

        ClientPhones.clear();

        if (!Test_SQL_Control_User.GetClientPhones(ClientID, ClientPhones))
        {
            LOG(ELogType::Test, "Failed to get client phones after adding");
            return;
        }

        if (ClientPhones.size() != TestPhones.size() + 1)
        {
            LOG(ELogType::Test,
                "Phone count after adding mismatch. Expected: " + std::to_string(TestPhones.size() + 1) +
                    ", got: " + std::to_string(ClientPhones.size()));
            return;
        }

        TEXT NewEmail = "TestName1.TestName2@newmail.com";

        if (!Test_SQL_Control_User.UpdateDataClient(ClientID, Test_SQL_Control_User.Email, NewEmail))
        {
            LOG(ELogType::Test, "Failed to update client email");
            return;
        }

        FoundClients.clear();
        std::vector<std::pair<TEXT, TEXT>> SearchByNewEmail = {{Test_SQL_Control_User.Email, NewEmail}};

        if (!Test_SQL_Control_User.FindClient(FoundClients, SearchByNewEmail))
        {
            LOG(ELogType::Test, "Failed to find client by new email");
            return;
        }

        if (FoundClients.empty() || FoundClients[0] != ClientID)
        {
            LOG(ELogType::Test, "Client not found by new email or ID mismatch");
            return;
        }

        if (!Test_SQL_Control_User.RemovePhone(1))
        {
            LOG(ELogType::Test, "Failed to remove phone");
            return;
        }

        ClientPhones.clear();

        if (!Test_SQL_Control_User.GetClientPhones(ClientID, ClientPhones))
        {
            LOG(ELogType::Test, "Failed to get client phones after removal");
            return;
        }

        if (ClientPhones.size() != TestPhones.size())
        {
            LOG(ELogType::Test,
                "Phone count after removal mismatch. Expected: " + std::to_string(TestPhones.size()) +
                    ", got: " + std::to_string(ClientPhones.size()));
            return;
        }

        if (!Test_SQL_Control_User.RemoveClient(ClientID))
        {
            LOG(ELogType::Error, "Failed to remove client");
            return;
        }

        FoundClients.clear();
        std::vector<std::pair<TEXT, TEXT>> searchById = {{Test_SQL_Control_User.Client_id, std::to_string(ClientID)}};

        if (!Test_SQL_Control_User.FindClient(FoundClients, searchById))
        {
            LOG(ELogType::Test, "Failed to search for client after removal");
            return;
        }

        if (!FoundClients.empty())
        {
            LOG(ELogType::Test, "Client still exists after removal");
            return;
        }

        ClientPhones.clear();

        if (!Test_SQL_Control_User.GetClientPhones(ClientID, ClientPhones))
        {
            LOG(ELogType::Test, "Failed to get client phones after client removal");
            return;
        }

        if (!ClientPhones.empty())
        {
            LOG(ELogType::Test, "Client phones still exist after client removal");
            return;
        }

        LOG(ELogType::Test, "All operations completed successfully");
    }
};
