#include"SetLoggerHandler.h"
#include"SetLoggerCommand.h"
#include"ShopFacade.h"

#include<memory>
#include<stdexcept>
#include<string>
#include<sstream>

SetLoggerHandler::SetLoggerHandler(std::shared_ptr<ShopFacade> facade):Handler(facade){
    if(facade == nullptr){
        throw std::invalid_argument("This Facade does not exist");
    }
}

bool SetLoggerHandler::handle(const std::string& input){
    std::istringstream iss (input);
    std::string command;
    iss >> command;
    if(command != "set_logger"){
        if(next_ != nullptr){
            return next_->handle(input);
        }
        return false;
    }
    std::string loggerType;
    if(!(iss >> loggerType)){
        throw std::invalid_argument("Wrong command arguments format");
    }
    std::string fileName;
    if(loggerType == "file" && !(iss >> fileName)){
        throw std::invalid_argument("Wrong command arguments format");
    }
    auto cmd = std::make_shared<SetLoggerCommand>(getFacade(), loggerType, fileName);
    getFacade()->executeCommand(cmd);
    return true;
}
