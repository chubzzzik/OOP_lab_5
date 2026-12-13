#pragma once

#include"Handler.h"

#include<string>
#include<memory>

class ShopFacade;

class ActivateDiscountHandler:public Handler{
    public:
    ActivateDiscountHandler(std::shared_ptr<ShopFacade> facade);
    bool handle(const std::string& input) override;
};
