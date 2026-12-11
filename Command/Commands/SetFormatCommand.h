#pragma once

#include"Command.h"

#include<memory>
#include<string>

class SetFormatCommand:public Command{
    private:
    std::string formatType_;

    public:
    SetFormatCommand(std::shared_ptr<ShopFacade> facade, const std::string& formatType);
    void execute() override;
};
