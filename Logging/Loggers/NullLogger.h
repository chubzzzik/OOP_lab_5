#pragma once

#include"ILogger.h"

#include<memory>

class LogEvent;

class NullLogger:public ILogger{
    public:
    void log(const LogEvent&) override;
    void setFormatter(std::unique_ptr<ILogFormatter>) override;
};