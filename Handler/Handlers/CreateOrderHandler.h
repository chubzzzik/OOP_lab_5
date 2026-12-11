#pragma once

#include"Handler.h"

#include<string>
#include<memory>

class ShopFacade;

class CreateOrderHandler:public Handler {
    public:
    CreateOrderHandler(std::shared_ptr<ShopFacade> facade);
    bool handle(const std::string& input) override;
};
