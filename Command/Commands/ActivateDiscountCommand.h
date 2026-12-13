#pragma once

#include"Command.h"

#include<memory>
#include<string>

class ActivateDiscountCommand:public Command{
    private:
    std::string discountType_;
    int value_;

    public:
    ActivateDiscountCommand(std::shared_ptr<ShopFacade> facade,
        const std::string& discountType, int value);
    void execute() override;
};
