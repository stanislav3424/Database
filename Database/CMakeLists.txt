cmake_minimum_required(VERSION 3.20)
set(PostgreSQL_ADDITIONAL_VERSIONS "17")
project(Database)
add_executable(Database main.cpp   "Test.h" "SQL_Control_Base.h" "SQL_Control_Base.cpp" "Loger.h" "SQL_Control_User.h" "SQL_Control_User.cpp" "SQL_SubClass.h")
add_subdirectory(C:/Users/Stas/source/repos/Database/libpqxx libpqxx-build) # Укажите путь к libpq++
target_compile_features(Database PRIVATE cxx_std_20) # Включите C++17
target_link_libraries(Database pqxx)