#include"AddProductHandler.h"
#include"AddProductCommand.h"
#include"ShopFacade.h"

#include<iomanip>
#include<memory>
#include<stdexcept>
#include<string>
#include<sstream>

AddProductHandler::AddProductHandler(std::shared_ptr<ShopFacade> facade):Handler(facade){
    if(facade == nullptr){
        throw std::invalid_argument("This Facade does not exist");
    }
}

bool AddProductHandler::handle(const std::string& input){
    std::istringstream iss(input);
    std::string action;
    std::string subject;
    iss >> action >> subject;
    if(action != "add" || subject != "product"){
        if(next_ != nullptr){
            return next_->handle(input);
        }
        return false;
    }

    std::string type;
    std::string name;
    int price;
    double weight;
    int quantity;
    if(!(iss >> type >> std::quoted(name) >> price >> weight >> quantity)){
        throw std::invalid_argument("Wrong command arguments format");
    }

    auto cmd = std::make_shared<AddProductCommand>(
        getFacade(), type, name, price, weight, quantity
    );
    getFacade()->executeCommand(cmd);
    return true;
}
