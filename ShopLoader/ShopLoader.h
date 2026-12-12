#pragma once

#include<string>

class ShopMemento;

class ShopLoader{
    public:
    ShopMemento load(const std::string& filename); 

};