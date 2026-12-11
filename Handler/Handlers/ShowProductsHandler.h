#pragma once

#include"Handler.h"

#include<string>
#include<memory>

class ShopFacade;

class ShowProductsHandler:public Handler {
    public:
    ShowProductsHandler(std::shared_ptr<ShopFacade> facade);
    bool handle(const std::string& input) override;
};
