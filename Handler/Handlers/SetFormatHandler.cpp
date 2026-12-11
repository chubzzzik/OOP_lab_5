#include"SetFormatHandler.h"
#include"SetFormatCommand.h"
#include"ShopFacade.h"

#include<memory>
#include<stdexcept>
#include<string>
#include<sstream>

SetFormatHandler::SetFormatHandler(std::shared_ptr<ShopFacade> facade):Handler(facade){
    if(facade == nullptr){
        throw std::invalid_argument("This Facade does not exist");
    }
}

bool SetFormatHandler::handle(const std::string& input){
    std::istringstream iss (input);
    std::string command;
    iss >> command;
    if(command != "set_format"){
        if(next_ != nullptr){
            return next_->handle(input);
        }
        return false;
    }
    std::string formatType;
    if(!(iss >> formatType)){
        throw std::invalid_argument("Wrong command arguments format");
    }
    auto cmd = std::make_shared<SetFormatCommand>(getFacade(), formatType);
    getFacade()->executeCommand(cmd);
    return true;
}
