#pragma once

#include<string>
#include<memory>

class ILogFormatter;

class FormatterFactory{
    public:
    std::unique_ptr<ILogFormatter> createFormatter(const std::string& type);
};