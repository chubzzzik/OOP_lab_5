#include"Command.h"

#include<memory>
#include<stdexcept>

Command::Command(std::shared_ptr<ShopFacade> facade){
    if(facade == nullptr){
        throw std::invalid_argument("This facade does not exist");
    }
    facade_ = facade;
}

std::shared_ptr<ShopFacade> Command::getFacade() const{
    auto locked = facade_.lock();
    if(locked == nullptr){
        throw std::logic_error("This Facade is not exist");
    }
    return locked;
}