#include"RemoveProductHandler.h"
#include"RemoveProductCommand.h"
#include"ShopFacade.h"

#include<memory>
#include<stdexcept>
#include<string>
#include<sstream>


RemoveProductHandler::RemoveProductHandler(std::shared_ptr<ShopFacade> facade):Handler(facade){
    if(facade == nullptr){
        throw std::invalid_argument("This Facade does not exist");
    }
}

bool RemoveProductHandler::handle(const std::string& input){
    std::istringstream iss (input);
    std::string action;
    std::string subject;
    iss >> action >> subject;
    if(action != "remove" || subject != "product"){
        if(next_ != nullptr){
            return next_->handle(input);
        }
        return false;
    }
    int id;
    if(!(iss >> id)){
        throw std::invalid_argument("Wrong command arguments format"); 
    }
    auto cmd = std::make_shared<RemoveProductCommand>(getFacade(), id);
    getFacade()->executeCommand(cmd);
    return true;
}