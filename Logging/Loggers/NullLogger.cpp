#include"NullLogger.h"

void NullLogger::log(const LogEvent&){
    return;
}

void NullLogger::setFormatter(std::unique_ptr<ILogFormatter>){
    return;
}