#pragma once

#include"Handler.h"

#include<string>
#include<memory>

class ShopFacade;

class SetFormatHandler:public Handler {
    public:
    SetFormatHandler(std::shared_ptr<ShopFacade> facade);
    bool handle(const std::string& input) override;
};
