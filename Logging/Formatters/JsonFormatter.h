#pragma once

#include"ILogFormatter.h"

#include<string>

class LogEvent;

class JsonFormatter:public ILogFormatter{
    public:
    std::string format(const LogEvent&) override;
};

std::string escapingJSON(const std::string&);