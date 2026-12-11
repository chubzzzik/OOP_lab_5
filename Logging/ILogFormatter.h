#pragma once

#include<string>

class LogEvent;

class ILogFormatter{
    public:
    virtual ~ILogFormatter() = default;

    virtual std::string format(const LogEvent&) = 0;
};