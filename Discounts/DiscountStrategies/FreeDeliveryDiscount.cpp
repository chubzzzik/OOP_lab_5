#include"FreeDeliveryDiscount.h"
#include"Order.h"

void FreeDeliveryDiscount::apply(Order& order) const {
    order.setFreeDelivery();
}

std::string FreeDeliveryDiscount::getType() const{
    return "free_delivery";
}