#include"DeliveryService.h"
#include"Order.h"
#include"Delivery.h"
#include"ILogger.h"
#include"LogEvent.h"

#include<stdexcept>
#include<memory>
#include<string>


DeliveryService::DeliveryService(int couriers, int pickupPoints, int postOffices,
        std::shared_ptr<ILogger> logger):
    couriers_(couriers), pickupPoints_(pickupPoints), postOffices_(postOffices), logger_(logger){
        if(couriers < 0){
            throw std::invalid_argument("Couriers count cannot be negative");
        }
        if(pickupPoints < 0){
            throw std::invalid_argument("Pickup points count cannot be negative");
        }
        if(postOffices < 0){
            throw std::invalid_argument("Post offices count cannot be negative");
        }
        if(logger == nullptr){
            throw std::invalid_argument("This logger does not exist");
        }
    }

bool DeliveryService::isAvailable(const Order& order){
    if(order.getDelivery() == nullptr){
        throw std::logic_error("Order has no delivery yet");
    }
    if(order.getDelivery()->isAvailable(order)){
        if(order.getDelivery()->getType() == "courier" && couriers_ > 0){
            return true;
        }
        if(order.getDelivery()->getType() == "pickup" && pickupPoints_ > 0){
            return true;
        }
        if(order.getDelivery()->getType() == "post" && postOffices_ > 0){
            return true;
        }
        return false;
    }
    return false;
}

int DeliveryService::calculateCost(const Order& order){
    if(order.getDelivery() == nullptr){
        throw std::logic_error("Order has no delivery yet");
    }
    return order.getDelivery()->getCost(order);
}

void DeliveryService::scheduleDelivery(Order& order, const std::shared_ptr<Delivery>& delivery){
    if(delivery == nullptr){
        throw std::invalid_argument("This delivery does not exist");
    }
    if(!(delivery->isAvailable(order))){
        LogEvent event(LogLevel::WARNING, "DELIVERY", "Delivery " + delivery->getType()
            + " is not available for order #" + std::to_string(order.getId()));
        logger_->log(event);
        throw std::logic_error("This delivery is not availabl for this order");
    }

    if(delivery->getType() == "courier" && couriers_ > 0){
        couriers_--;
    }
    else if(delivery->getType() == "pickup" && pickupPoints_ > 0){
        pickupPoints_--;
    }
    else if(delivery->getType() == "post" && postOffices_ > 0){
        postOffices_--;
    }
    else{
        LogEvent event(LogLevel::WARNING, "DELIVERY", "No resources for delivery "
            + delivery->getType() + ", order #" + std::to_string(order.getId()));
        logger_->log(event);
        throw std::logic_error("There are no resources left for this delivery");
    }

    order.setDelivery(delivery);
    LogEvent event(LogLevel::INFO, "DELIVERY", "Delivery " + delivery->getType()
        + " scheduled for order #" + std::to_string(order.getId()));
    logger_->log(event);
}
