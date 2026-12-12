#pragma once

#include"Command.h"

#include<memory>
#include<string>

class LoadShopCommand:public Command{
    private:
    std::string filename_;

    public:
    LoadShopCommand(std::shared_ptr<ShopFacade> facade, const std::string& filename);
    void execute() override;
};
