#pragma once

#include"Handler.h"

#include<string>
#include<memory>

class ShopFacade;

class RemoveProductHandler:public Handler {
    public:
    RemoveProductHandler(std::shared_ptr<ShopFacade> facade);
    bool handle(const std::string& input) override;
};
