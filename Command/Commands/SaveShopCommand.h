#pragma once

#include"Command.h"

#include<memory>
#include<string>

class SaveShopCommand:public Command{
    private:
    std::string filename_;

    public:
    SaveShopCommand(std::shared_ptr<ShopFacade> facade, const std::string& filename);
    void execute() override;
};
