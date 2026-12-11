#pragma once

#include"ShopFacade.h"

#include<memory>
#include<string>

class Handler{
    protected:
    std::shared_ptr<Handler> next_;

    std::weak_ptr<ShopFacade> facade_;
    std::shared_ptr<ShopFacade> getFacade() const;

    public:
    Handler(std::shared_ptr<ShopFacade> facade);
    Handler() = default;
    virtual ~Handler() = default;
    virtual bool handle(const std::string& input) = 0;
    std::shared_ptr<Handler> setNext(std::shared_ptr<Handler> next);

};

