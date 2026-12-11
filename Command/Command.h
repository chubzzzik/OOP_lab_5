#pragma once

#include<memory>

class ShopFacade;

class Command{
    protected:
    std::weak_ptr<ShopFacade> facade_;

    std::shared_ptr<ShopFacade> getFacade() const;
    
    public:
    Command(std::shared_ptr<ShopFacade> facade);
    virtual ~Command() = default;
    virtual void execute() = 0;
};