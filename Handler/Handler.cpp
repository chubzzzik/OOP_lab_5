#include"Handler.h"

#include<memory>
#include<stdexcept>

Handler::Handler(std::shared_ptr<ShopFacade> facade){
    if(facade == nullptr){
        throw std::invalid_argument("This facade does not exist");
    }
    facade_ = facade;
}

std::shared_ptr<Handler> Handler::setNext(std::shared_ptr<Handler> next){
    if(next == nullptr){
        throw std::invalid_argument("This Handler does not exist");
    }
    next_ = next;
    return next_;
}

std::shared_ptr<ShopFacade> Handler::getFacade() const{
    auto locked = facade_.lock();
    if(locked == nullptr){
        throw std::logic_error("This Facade is not exist");
    }
    return locked;
}