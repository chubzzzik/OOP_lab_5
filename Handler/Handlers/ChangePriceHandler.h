#pragma once

#include"Handler.h"

#include<string>
#include<memory>

class ShopFacade;

class ChangePriceHandler:public Handler {
    public:
    ChangePriceHandler(std::shared_ptr<ShopFacade> facade);
    bool handle(const std::string& input) override;
};
