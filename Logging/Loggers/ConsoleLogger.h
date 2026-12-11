#pragma once

#include"ILogger.h"

#include<memory>

class LogEvent;

class ConsoleLogger:public ILogger{
    private:
    std::unique_ptr<ILogFormatter> formatter_;

    public:
    void log(const LogEvent&) override;
    void setFormatter(std::unique_ptr<ILogFormatter>) override;
};