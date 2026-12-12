#pragma once 

#include<string>

class Order;

class Discount {
    public:
    virtual ~Discount() = default;
    virtual void apply(Order&) const = 0;
    virtual std::string getType() const = 0;
};