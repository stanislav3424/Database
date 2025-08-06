#pragma once

#include "SQL_Control_Base.h"
#include <vector>

class SQL_Control_User : public SQL_Control_Base
{
    // ћетод, создающий структуру Ѕƒ (таблицы).
    // ћетод, позвол€ющий добавить нового клиента.
    // ћетод, позвол€ющий добавить телефон дл€ существующего клиента.
    // ћетод, позвол€ющий изменить данные о клиенте.
    // ћетод, позвол€ющий удалить телефон у существующего клиента.
    // ћетод, позвол€ющий удалить существующего клиента.
    // ћетод, позвол€ющий найти клиента по его данным Ч имени, фамилии, email или телефону.

public:
    const std::string ClientsTable = "clients";
        //
    const std::string Client_id = "client_id";
    const std::string First_name = "first_name";
    const std::string Last_name = "last_name";
    const std::string Email = "email";


    const std::string PhonesTable = "phones";
        //
    const std::string Phone_ID = "phone_id";
    const std::string Phone_Number = "phone_number";

public:
    bool CreateTables();
    bool AddClient(const TEXT& FirstName, const TEXT& LastName, const TEXT& Email, const std::vector<int>& Phones);
    bool AddPhoneToClient(int ClientId, int PhoneNumber);
    bool UpdateDataClient(int ClientId, const TEXT& TargetNameValue, const TEXT& SetValue);
    bool RemovePhone(int PhoneId);
    bool RemoveClient(int ClientId);
    bool FindClient(std::vector<int>& ReturnClientsId, std::vector<std::pair<TEXT, TEXT>>& Keys);
    bool GetClientPhones(int ClientId, std::vector<int>& OutPhones);
};