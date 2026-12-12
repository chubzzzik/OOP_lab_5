#pragma once

#include"Handler.h"

#include<string>
#include<memory>

class ShopFacade;

class LoadShopHandler:public Handler{
    public:
    LoadShopHandler(std::shared_ptr<ShopFacade> facade);
    bool handle(const std::string& input) override;
};
