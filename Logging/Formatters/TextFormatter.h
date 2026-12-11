#pragma once

#include"ILogFormatter.h"

#include<string>

class LogEvent;

class TextFormatter:public ILogFormatter{
    public:
    std::string format(const LogEvent&) override;
};