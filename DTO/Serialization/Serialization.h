#pragma once

#include"ProductData.h"
#include"WarehouseStockData.h"
#include"OrderItemData.h"
#include"OrderData.h"
#include"ShopSettingsData.h"
#include"ShopMemento.h"

#include<string>
#include<cstdint>

std::string ProductDataSerializator(const ProductData&);
ProductData ProductDataDeserializator(const std::string& json);

std::string WarehouseStockDataSerializator(const WarehouseStockData&);
WarehouseStockData WarehouseStockDataDeserializator(const std::string& json);

std::string OrderItemDataSerializator(const OrderItemData&);
OrderItemData OrderItemDataDeserializator(const std::string& json);
std::string OrderDataSerializator(const OrderData&);
OrderData OrderDataDeserializator(const std::string& json);

std::string ShopSettingsDataSerializator(const ShopSettingsData&);
ShopSettingsData ShopSettingsDataDeserializator(const std::string& json);

std::string ShopMementoSerializator(const ShopMemento&);
ShopMemento ShopMementoDeserializator(const std::string& json,
    int version, std::uint32_t checksum);