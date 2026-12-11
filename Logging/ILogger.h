#pragma once

#include<memory>

class LogEvent;
class ILogFormatter;

class ILogger{
    public:
    virtual ~ILogger() = default;
    
    virtual void log(const LogEvent&) = 0;
    virtual void setFormatter(std::unique_ptr<ILogFormatter>) = 0;
};