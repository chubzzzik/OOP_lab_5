#pragma once

#include"Handler.h"

#include<string>
#include<memory>

class ShopFacade;

class AddProductHandler:public Handler {
    public:
    AddProductHandler(std::shared_ptr<ShopFacade> facade);
    bool handle(const std::string& input) override;
};
