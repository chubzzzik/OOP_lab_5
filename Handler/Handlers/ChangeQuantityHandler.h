#pragma once

#include"Handler.h"

#include<string>
#include<memory>

class ShopFacade;

class ChangeQuantityHandler:public Handler {
    public:
    ChangeQuantityHandler(std::shared_ptr<ShopFacade> facade);
    bool handle(const std::string& input) override;
};
