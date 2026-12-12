#pragma once

#include"Handler.h"

#include<string>
#include<memory>

class ShopFacade;

class SaveShopHandler:public Handler{
    public:
    SaveShopHandler(std::shared_ptr<ShopFacade> facade);
    bool handle(const std::string& input) override;
};
