#include"SetLoggerCommand.h"
#include"ShopFacade.h"

#include<memory>
#include<string>

SetLoggerCommand::SetLoggerCommand(std::shared_ptr<ShopFacade> facade, const std::string& loggerType,
    const std::string& fileName):Command(facade), loggerType_(loggerType), fileName_(fileName){
}

void SetLoggerCommand::execute(){
    getFacade()->setLogger(loggerType_, fileName_);
}
