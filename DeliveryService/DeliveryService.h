#pragma once

#include"Delivery.h"

#include<memory>

class Order;
class ILogger;

class DeliveryService{
    private:
    int couriers_;
    int pickupPoints_;
    int postOffices_;
    std::shared_ptr<ILogger> logger_;

    public:
    ~DeliveryService() = default;
    DeliveryService(int couriers, int pickupPoints, int postOffices,
        std::shared_ptr<ILogger> logger);
    bool isAvailable(const Order&);
    int calculateCost(const Order&);
    void scheduleDelivery(Order& order, const std::shared_ptr<Delivery>& delivery);
};
