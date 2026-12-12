#include"SaveShopHandler.h"
#include"SaveShopCommand.h"
#include"ShopFacade.h"

#include<memory>
#include<stdexcept>
#include<string>
#include<sstream>

SaveShopHandler::SaveShopHandler(std::shared_ptr<ShopFacade> facade):Handler(facade){
    if(facade == nullptr){
        throw std::invalid_argument("This Facade does not exist");
    }
}

bool SaveShopHandler::handle(const std::string& input){
    std::istringstream iss(input);
    std::string command;
    iss >> command;
    if(command != "save"){
        if(next_ != nullptr){
            return next_->handle(input);
        }
        return false;
    }

    std::string filename;
    if(!(iss >> filename)){
        throw std::invalid_argument("Wrong command arguments format");
    }

    auto cmd = std::make_shared<SaveShopCommand>(getFacade(), filename);
    getFacade()->executeCommand(cmd);
    return true;
}
