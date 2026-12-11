#pragma once

#include"ILogFormatter.h"

#include<string>

class LogEvent;

class CsvFormatter:public ILogFormatter{
    public:
    std::string format(const LogEvent&) override;
};

std::string escapingCSV(const std::string&);