#include"SaveShopCommand.h"
#include"ShopFacade.h"

#include<memory>
#include<string>

SaveShopCommand::SaveShopCommand(std::shared_ptr<ShopFacade> facade, const std::string& filename):
    Command(facade), filename_(filename){
}

void SaveShopCommand::execute(){
    getFacade()->saveShop(filename_);
}
