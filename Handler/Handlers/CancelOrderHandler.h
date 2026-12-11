#pragma once

#include"Handler.h"

#include<string>
#include<memory>

class ShopFacade;

class CancelOrderHandler:public Handler {
    public:
    CancelOrderHandler(std::shared_ptr<ShopFacade> facade);
    bool handle(const std::string& input) override;
};
