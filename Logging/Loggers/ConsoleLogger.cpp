#include"ConsoleLogger.h"
#include"ILogFormatter.h"
#include"LogEvent.h"

#include<memory>
#include<stdexcept>
#include<iostream>

void ConsoleLogger::log(const LogEvent& event){
    if(formatter_ == nullptr){
        throw std::logic_error("Formatter does not picked yet");
    }
    std::cout << formatter_->format(event) << "\n";
}

void ConsoleLogger::setFormatter(std::unique_ptr<ILogFormatter> formatter){
    if(formatter == nullptr){
        throw std::invalid_argument("This formatter does not exist");
    }
    formatter_ = std::move(formatter);
}
