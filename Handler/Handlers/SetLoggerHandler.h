#pragma once

#include"Handler.h"

#include<string>
#include<memory>

class ShopFacade;

class SetLoggerHandler:public Handler {
    public:
    SetLoggerHandler(std::shared_ptr<ShopFacade> facade);
    bool handle(const std::string& input) override;
};
