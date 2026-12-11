#include"LoggingProxy.h"
#include"ConsoleLogger.h"
#include"FileLogger.h"
#include"NullLogger.h"
#include"FormatterFactory.h"

#include<memory>
#include<stdexcept>
#include<iostream>

LoggingProxy::LoggingProxy(std::unique_ptr<ILogger> logger){
    if(logger == nullptr){
        throw std::invalid_argument("This logger is not exist");
    }
    currentLogger_ = std::move(logger);
}

void LoggingProxy::log(const LogEvent& event){
    if(currentLogger_ == nullptr){
        throw std::logic_error("Logger does not picked yet");
    }
    try{
        currentLogger_->log(event);
    }
    catch(const std::exception& error){
        std::cerr << "Logging error: " << error.what() << std::endl;
    }
}

void LoggingProxy::setLogger(std::unique_ptr<ILogger> logger){
    if(logger == nullptr){
        throw std::invalid_argument("This logger is not exist");
    }
    currentLogger_ = std::move(logger);
}

void LoggingProxy::setFormatter(std::unique_ptr<ILogFormatter> formatter){
    if(formatter == nullptr){
        throw std::invalid_argument("This formatter is not exist");
    }
    if(currentLogger_ == nullptr){
        throw std::logic_error("Logger does not picked yet");
    }
    currentLogger_->setFormatter(std::move(formatter));
}

void LoggingProxy::setLoggerFromString(const std::string& input,
    const std::string& name){
        std::unique_ptr<ILogger> logger;
        if(input == "console"){
            logger = std::make_unique<ConsoleLogger>();
        }
        else if(input == "file"){
            if(name == ""){
                throw std::invalid_argument("Empty filename");
            }
            logger = std::make_unique<FileLogger>(name);
        }
        else if(input == "null"){
            logger = std::make_unique<NullLogger>();
        }
        else{
            throw std::invalid_argument("Unknown Logger type");
        }

        this->setLogger(std::move(logger));
        this->setFormatterFromString(formatterType_);
}

void LoggingProxy::setFormatterFromString(const std::string& input){
    FormatterFactory factory;
    auto formatter = factory.createFormatter(input);
    this->setFormatter(std::move(formatter));
    formatterType_ = input;
}