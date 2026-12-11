#include"FormatterFactory.h"
#include"TextFormatter.h"
#include"JsonFormatter.h"
#include"CsvFormatter.h"

#include<string>
#include<memory>
#include<stdexcept>

std::unique_ptr<ILogFormatter> FormatterFactory::createFormatter(const std::string& type){
    if(type == "text"){
        return std::make_unique<TextFormatter>();
    }
    if(type == "json"){
        return std::make_unique<JsonFormatter>();
    }
    if(type == "csv"){
        return std::make_unique<CsvFormatter>();
    }

    throw std::invalid_argument("Unknown formatter type");
}