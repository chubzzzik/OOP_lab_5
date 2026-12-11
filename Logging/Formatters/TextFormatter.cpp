#include"TextFormatter.h"
#include"LogEvent.h"

#include<string>
#include<sstream>

std::string TextFormatter::format(const LogEvent& event){
    std::string timestamp = event.timestamp;
    auto separator = timestamp.find('T');
    if(separator != std::string::npos){
        timestamp[separator] = ' ';
    }

    std::ostringstream oss;
    oss << "[" << timestamp << "] "
        << "[" << levelToString(event.level) << "] "
        << "[" << event.source << "] "
        << event.message;
    return oss.str();
}
