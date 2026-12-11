#pragma once

#include"ILogger.h"

#include<memory>
#include<fstream>

class LogEvent;

class FileLogger:public ILogger{
    private:
    std::unique_ptr<ILogFormatter> formatter_;
    std::ofstream file_;

    public:
    explicit FileLogger(const std::string& filename);

    FileLogger(const FileLogger&) = delete;
    FileLogger& operator=(const FileLogger&) = delete;

    void log(const LogEvent&) override;
    void setFormatter(std::unique_ptr<ILogFormatter>) override;
};