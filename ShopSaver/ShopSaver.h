#pragma once

#include<string>

class ShopFacade;

class ShopSaver{
    public:
    void save(const ShopFacade& facade, const std::string& filename);
};