#include"ShopMemento.h"
#include"ProductData.h"
#include"WarehouseStockData.h"
#include"OrderData.h"
#include"ShopSettingsData.h"

#include<vector>

ShopMemento::ShopMemento(std::vector<ProductData> p ,std::vector<WarehouseStockData> w,
            std::vector<OrderData> o, ShopSettingsData s,
            int version, int checksum) : version_(version), checksum_(checksum){
                productsData_ = p;
                warehouseStock_ = w;
                ordersData_ = o;
                shopSettings_ = s;
            }

std::vector<ProductData> ShopMemento::getProductData() const{
    return productsData_;
}

std::vector<WarehouseStockData> ShopMemento::getWarehouseStock() const{
    return warehouseStock_;
}

std::vector<OrderData> ShopMemento::getOrdersData() const{
    return ordersData_;
}

ShopSettingsData ShopMemento::getShopSettings() const{
    return shopSettings_;
}

int ShopMemento::getVersion() const{
    return version_;
}

int ShopMemento::getChecksum() const{
    return checksum_;
}
