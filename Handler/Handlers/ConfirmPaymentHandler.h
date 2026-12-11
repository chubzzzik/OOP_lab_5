#pragma once

#include"Handler.h"

#include<string>
#include<memory>

class ShopFacade;

class ConfirmPaymentHandler:public Handler {
    public:
    ConfirmPaymentHandler(std::shared_ptr<ShopFacade> facade);
    bool handle(const std::string& input) override;
};
