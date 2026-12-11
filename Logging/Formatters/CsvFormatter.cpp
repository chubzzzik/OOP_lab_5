#include"CsvFormatter.h"
#include"LogEvent.h"

#include<string>
#include<sstream>

std::string escapingCSV(const std::string& input){
    const bool needsQuotes = input.find_first_of(";\"\n\r\\") != std::string::npos;
    std::ostringstream oss;
    if(needsQuotes){
        oss << '"';
    }
    for(char curr : input){
        if(curr == '"'){
            oss << "\"\"";
        }
        else{
            oss << curr;
        }
    }
    if(needsQuotes){
        oss << '"';
    }
    return oss.str();
}

std::string CsvFormatter::format(const LogEvent& event){
    std::string timestamp = event.timestamp;
    auto separator = timestamp.find('T');
    if(separator != std::string::npos){
        timestamp[separator] = ' ';
    }

    std::ostringstream oss;
    oss << escapingCSV(timestamp) << ";"
        << escapingCSV(levelToString(event.level)) << ";"
        << escapingCSV(event.source) << ";"
        << escapingCSV(event.message);
    return oss.str();
}
