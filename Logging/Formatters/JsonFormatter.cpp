#include"JsonFormatter.h"
#include"LogEvent.h"

#include<string>
#include<sstream>
#include<iomanip>

std::string escapingJSON(const std::string& input){
    std::ostringstream oss;
    for(unsigned char curr : input){
        switch(curr){
        case '"':
            oss << "\\\"";
            break;
        case '\\':
            oss << "\\\\";
            break;
        case '\n':
            oss << "\\n";
            break;
        case '\r':
            oss << "\\r";
            break;
        case '\t':
            oss << "\\t";
            break;
        default:
            if(curr < 0x20){
                oss << "\\u00" << std::hex << std::setw(2) << std::setfill('0')
                    << static_cast<int>(curr) << std::dec << std::setfill(' ');
            }
            else{
                oss << static_cast<char>(curr);
            }
            break;
        }
    }
    return oss.str();
}

std::string JsonFormatter::format(const LogEvent& event){
    std::ostringstream oss;
    oss << "{"
    << "\"timestamp\": \"" << event.timestamp << "\", "
    << "\"level\": \"" << levelToString(event.level) << "\", "
    << "\"source\": \"" << escapingJSON(event.source) << "\", "
    << "\"message\": \"" << escapingJSON(event.message) << "\""
    << "}";
    return oss.str();
}
