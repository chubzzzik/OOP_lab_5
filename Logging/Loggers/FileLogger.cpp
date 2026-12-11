#include"FileLogger.h"
#include"ILogFormatter.h"
#include"LogEvent.h"

#include<fstream>
#include<memory>
#include<stdexcept>
#include<iostream>

FileLogger::FileLogger(const std::string& filename):file_(filename, std::ios::app){
    if(!file_.is_open()){
        throw std::runtime_error("File cannot be opened");
    }
}

void FileLogger::log(const LogEvent& event){
    if(formatter_ == nullptr){
        throw std::logic_error("Formatter does not picked yet");
    }
    file_ << formatter_->format(event) << "\n";
    file_.flush();
    if(file_.fail()){
        throw std::runtime_error("Failed to write to log file");
    }
}

void FileLogger::setFormatter(std::unique_ptr<ILogFormatter> formatter){
    if(formatter == nullptr){
        throw std::invalid_argument("This formatter does not exist");
    }
    formatter_ = std::move(formatter);
}
