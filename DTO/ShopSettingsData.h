#pragma once

#include<string>

struct ShopSettingsData{
    int maxActiveOrders;
    int warehouseLoadLimit;
    std::string defaultDeliveryType;
    std::string region;
};
