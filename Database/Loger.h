#pragma once

#include <iostream>

enum class ELogType
{
    Error,
    Warning,
    Message,
    Test,
};

#define LOG(LogType, Message) Logger::Log(LogType, Message)

class Logger
{
public:
    virtual ~Logger() {};

    static void Log(ELogType LogType, const std::string& Message)
    {
        std::cout << GetColor(LogType) << GetLabel(LogType) << Message << "\033[0m" << std::endl;
    }


private:
    static const char* GetColor(ELogType LogType)
    {
        switch (LogType)
        {
        case ELogType::Error:
            return "\033[1;31m";
        case ELogType::Warning:
            return "\033[1;33m";
        case ELogType::Test:
            return "\033[1;33m";
        default:
            return "\033[1;32m";
        }
    }

    static const char* GetLabel(ELogType LogType)
    {
        switch (LogType)
        {
        case ELogType::Error:
            return "[ERROR]___";
        case ELogType::Warning:
            return "[WARNING]_";
        case ELogType::Test:
            return "[TEST]____";
        default:
            return "";
        }
    }
};
