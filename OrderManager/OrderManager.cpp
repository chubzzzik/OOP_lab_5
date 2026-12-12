#include"OrderManager.h"
#include"OrderEvent.h"
#include"OrderStatus.h"
#include"Order.h"
#include"ILogger.h"
#include"LogEvent.h"

#include<iostream>
#include<algorithm>
#include<stdexcept>
#include<memory>
#include<string>
#include<sstream>

const std::string ORDER = "ORDER";

OrderManager::OrderManager(std::shared_ptr<ILogger> logger):logger_(logger){
    if(logger == nullptr){
        throw std::invalid_argument("This logger does not exist");
    }
}

int OrderManager::createOrder(const std::string& customer, const std::string& region){
    auto order = std::make_shared<Order>(customer, OrderStatus::Pending, region);
    order->subscribe(this);
    orders_.emplace(order->getId(),order);
    
    auto it = std::find(customers_.begin(),customers_.end(), customer);
    if(it == customers_.end()){
        customers_.push_back(customer);
    }
    activeOrders_++;

    LogEvent event(LogLevel::INFO, ORDER, "Order #"
        + std::to_string(order->getId()) + " created, customer " + customer +
        ", status PENDING");
    logger_->log(event);

    return order->getId();
}

void OrderManager::cancelOrder(int orderId){
    auto it = orders_.find(orderId);
    if(it == orders_.end()){
        throw std::invalid_argument("This id does not exist");
    }
    if(it->second->getStatus() == OrderStatus::Pending || it->second->getStatus() == OrderStatus::Paid){
        it->second->setStatus(OrderStatus::Cancelled);

        LogEvent event(LogLevel::INFO, ORDER, "Order #"
        + std::to_string(it->second->getId()) + " cancelled, status CANCELLED");
        logger_->log(event);

        return;
    }
    throw std::logic_error("You cannot cancel this order");
}

void OrderManager::confirmPayment(int orderId){
    auto it = orders_.find(orderId);
    if(it == orders_.end()){
        throw std::invalid_argument("This id does not exist");
    }
    if(it->second->getStatus() == OrderStatus::Pending){
        it->second->setStatus(OrderStatus::Paid);

        LogEvent event(LogLevel::INFO, ORDER, "Order #"
        + std::to_string(it->second->getId()) + " paid, status PAID");
        logger_->log(event);

        return;
    }
    throw std::logic_error("Order already paid or cancelled");
}

void OrderManager::shipOrder(int orderId){
    auto it = orders_.find(orderId);
    if(it == orders_.end()){
        throw std::invalid_argument("This id does not exist");
    }
    if(it->second->getStatus() == OrderStatus::Paid){
        it->second->setStatus(OrderStatus::Shipped);

        LogEvent event(LogLevel::INFO, ORDER, "Order #"
        + std::to_string(it->second->getId()) + " shipped, status SHIPPED");
        logger_->log(event);

        return;
    }
    throw std::logic_error("Order already shipped or cancelled");
}

void OrderManager::deliverOrder(int orderId){
    auto it = orders_.find(orderId);
    if(it == orders_.end()){
        throw std::invalid_argument("This id does not exist");
    }
    if(it->second->getStatus() == OrderStatus::Shipped){
        it->second->setStatus(OrderStatus::Delivered);

        LogEvent event(LogLevel::INFO, ORDER, "Order #"
        + std::to_string(it->second->getId()) + " delivered, status DELIVERED");
        logger_->log(event);

        return;
    }
    throw std::logic_error("Order already delivered or cancelled");
}

void OrderManager::getStatistics() const{
    std::cout << "Количество активных заказов: " << activeOrders_
    << "\nОборот: " << turnover_ << "\nКоличество клиентов: " << customers_.size()
    << "\n Общее кол-во заказов: " << orders_.size() << "\n";
}

void OrderManager::onOrderEvent(const OrderEvent& event){
    if(event.getNewStatus() == OrderStatus::Paid){
        for(const auto& t : orders_){
            if(t.second->getId() == event.getId()){
                turnover_ += t.second->getTotalPrice();
                return;
            }
        }
        LogEvent warningEvent(LogLevel::WARNING, ORDER, "Paid event from unknown order #"
            + std::to_string(event.getId()) + ", turnover not updated");
        logger_->log(warningEvent);
    }

    else if(event.getNewStatus() == OrderStatus::Cancelled){
        if(activeOrders_ == 0){
            LogEvent warningEvent(LogLevel::WARNING, ORDER,
                "Cancellation at zero active orders counter: state desynchronization");
            logger_->log(warningEvent);
            return;
        }
        activeOrders_--;
    }

    else if(event.getNewStatus() == OrderStatus::Delivered){
        if(activeOrders_ == 0){
            LogEvent warningEvent(LogLevel::WARNING, ORDER,
                "Delivery at zero active orders counter: state desynchronization");
            logger_->log(warningEvent);
            return;
        }
        activeOrders_--;
    }
}

std::shared_ptr<Order> OrderManager::findById(int orderId) const{
    auto it = orders_.find(orderId);
    if(it == orders_.end()){
        throw std::invalid_argument("This id does not exist");
    }
    return it->second;
}

bool OrderManager::isProductReserved(int productId) const{
    for(auto t : orders_){
        if(t.second->getStatus() == OrderStatus::Pending || t.second->getStatus() == OrderStatus::Paid){
            for(auto it : t.second->getItems()){
                if(it->getId() == productId){
                    return true;
                }
            }
        }
    }
    return false;
}

void OrderManager::listOrders(){
    std::ostringstream output;
    for(auto& t : orders_){
        output << *(t.second);
    }

    std::string text = output.str();
    if(!text.empty() && text.back() == '\n'){
        text.pop_back();
    }
    if(!text.empty()){
        std::cout << text << "\n";
    }

    LogEvent event(LogLevel::INFO, ORDER, text.empty() ? "No orders" : text);
    logger_->log(event);
}

const std::unordered_map<int, std::shared_ptr<Order>>& OrderManager::getOrders() const{
    return orders_;
}

void OrderManager::restoreOrders(const std::unordered_map<int, std::shared_ptr<Order>>& orders){
    std::vector<std::string> restoredCustomers;
    int restoredTurnover = 0;
    int restoredActiveOrders = 0;

    for(const auto& entry : orders){
        if(entry.second == nullptr || entry.first != entry.second->getId()){
            throw std::invalid_argument("Invalid restored order data");
        }

        const auto& order = entry.second;
        const OrderStatus status = order->getStatus();
        if(status == OrderStatus::Pending || status == OrderStatus::Paid ||
            status == OrderStatus::Shipped){
            restoredActiveOrders++;
        }
        if(status == OrderStatus::Paid || status == OrderStatus::Shipped ||
            status == OrderStatus::Delivered){
            restoredTurnover += order->getTotalPrice();
        }

        const std::string& customer = order->getCustomer();
        if(std::find(restoredCustomers.begin(), restoredCustomers.end(), customer) ==
            restoredCustomers.end()){
            restoredCustomers.push_back(customer);
        }
        order->subscribe(this);
    }

    orders_ = orders;
    customers_ = restoredCustomers;
    turnover_ = restoredTurnover;
    activeOrders_ = restoredActiveOrders;
}