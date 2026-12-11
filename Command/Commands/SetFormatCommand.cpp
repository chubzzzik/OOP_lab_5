#include"SetFormatCommand.h"
#include"ShopFacade.h"

#include<memory>
#include<string>

SetFormatCommand::SetFormatCommand(std::shared_ptr<ShopFacade> facade, const std::string& formatType):
        Command(facade), formatType_(formatType){
}

void SetFormatCommand::execute(){
    getFacade()->setFormat(formatType_);
}
