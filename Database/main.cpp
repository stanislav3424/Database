#include <windows.h>
#include <iostream>
#include "Test.h"

static void SetConsoleToUTF8()
{
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
    std::ios_base::sync_with_stdio(false);
    std::wcout.imbue(std::locale(""));
}

int main()
{
    SetConsoleToUTF8();

    //Tests::Test_1();
    //Tests::Test_2();
    //Tests::AddLine();
    Tests::Test_SQL_Control_User();
    


    return 0;
}