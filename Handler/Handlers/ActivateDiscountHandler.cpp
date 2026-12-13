#include"ActivateDiscountHandler.h"
#include"ActivateDiscountCommand.h"
#include"ShopFacade.h"

#include<memory>
#include<stdexcept>
#include<string>
#include<sstream>

ActivateDiscountHandler::ActivateDiscountHandler(std::shared_ptr<ShopFacade> facade):Handler(facade){
    if(facade == nullptr){
        throw std::invalid_argument("This Facade does not exist");
    }
}

bool ActivateDiscountHandler::handle(const std::string& input){
    std::istringstream iss(input);
    std::string action;
    std::string subject;
    iss >> action >> subject;
    if(action != "activate" || subject != "discount"){
        if(next_ != nullptr){
            return next_->handle(input);
        }
        return false;
    }

    std::string discountType;
    int value;
    if(!(iss >> discountType >> value)){
        throw std::invalid_argument("Wrong command arguments format");
    }

    auto cmd = std::make_shared<ActivateDiscountCommand>(getFacade(), discountType, value);
    getFacade()->executeCommand(cmd);
    return true;
}
