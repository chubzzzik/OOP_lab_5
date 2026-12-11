#pragma once

#include"Command.h"

#include<memory>
#include<string>

class SetLoggerCommand:public Command{
    private:
    std::string loggerType_;
    std::string fileName_;

    public:
    SetLoggerCommand(std::shared_ptr<ShopFacade> facade, const std::string& loggerType,
        const std::string& fileName = "");
    void execute() override;
};
