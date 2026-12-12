#pragma once

#include"Discount.h"

class PercentDiscount:public Discount{
    public:
    void apply(Order&) const override;
    std::string getType() const override;
};