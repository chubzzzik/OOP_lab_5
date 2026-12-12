#include"LoadShopCommand.h"
#include"ShopFacade.h"

#include<memory>
#include<string>

LoadShopCommand::LoadShopCommand(std::shared_ptr<ShopFacade> facade, const std::string& filename):
    Command(facade), filename_(filename){
}

void LoadShopCommand::execute(){
    getFacade()->loadShop(filename_);
}
