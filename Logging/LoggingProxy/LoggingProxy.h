#pragma once

#include"ILogger.h"
#include"ILogFormatter.h"

#include<memory>
#include<string>

class LogEvent;

class LoggingProxy:public ILogger{
    private:
    std::unique_ptr<ILogger> currentLogger_;
    std::string formatterType_ = "text";

    public:
    LoggingProxy(std::unique_ptr<ILogger>);
    void log(const LogEvent&) override;
    void setLogger(std::unique_ptr<ILogger>);
    void setFormatter(std::unique_ptr<ILogFormatter>) override;
    void setLoggerFromString(const std::string&, const std::string& name = "");
    void setFormatterFromString(const std::string&);
};