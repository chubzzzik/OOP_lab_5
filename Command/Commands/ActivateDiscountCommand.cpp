#include"ActivateDiscountCommand.h"
#include"ShopFacade.h"

#include<memory>
#include<string>

ActivateDiscountCommand::ActivateDiscountCommand(std::shared_ptr<ShopFacade> facade,
        const std::string& discountType, int value):
    Command(facade), discountType_(discountType), value_(value){
}

void ActivateDiscountCommand::execute(){
    getFacade()->activateDiscount(discountType_, value_);
}
