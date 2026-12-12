#include"LoadShopHandler.h"
#include"LoadShopCommand.h"
#include"ShopFacade.h"

#include<memory>
#include<stdexcept>
#include<string>
#include<sstream>

LoadShopHandler::LoadShopHandler(std::shared_ptr<ShopFacade> facade):Handler(facade){
    if(facade == nullptr){
        throw std::invalid_argument("This Facade does not exist");
    }
}

bool LoadShopHandler::handle(const std::string& input){
    std::istringstream iss(input);
    std::string command;
    iss >> command;
    if(command != "load"){
        if(next_ != nullptr){
            return next_->handle(input);
        }
        return false;
    }

    std::string filename;
    if(!(iss >> filename)){
        throw std::invalid_argument("Wrong command arguments format");
    }

    auto cmd = std::make_shared<LoadShopCommand>(getFacade(), filename);
    getFacade()->executeCommand(cmd);
    return true;
}
