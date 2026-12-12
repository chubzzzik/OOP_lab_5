#pragma once

#include"ProductData.h"
#include"WarehouseStockData.h"
#include"OrderData.h"
#include"ShopSettingsData.h"

#include<vector>



class ShopMemento{
    private:
    std::vector<ProductData> productsData_;
    std::vector<WarehouseStockData> warehouseStock_;
    std::vector<OrderData> ordersData_;
    ShopSettingsData shopSettings_;
    int version_;
    int checksum_;

    public:
    ShopMemento(std::vector<ProductData>,std::vector<WarehouseStockData>,
            std::vector<OrderData>, ShopSettingsData,
            int version, int checksum);
    std::vector<ProductData> getProductData() const;
    std::vector<WarehouseStockData> getWarehouseStock() const;
    std::vector<OrderData> getOrdersData() const;
    ShopSettingsData getShopSettings() const;
    int getVersion() const;
    int getChecksum() const;
};