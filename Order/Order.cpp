#include"Order.h"
#include"OrderEvent.h"

#include<algorithm>
#include<stdexcept>
#include<iostream>
#include<memory>
#include<chrono>
#include<ctime>
#include<iomanip>
#include<sstream>

int Order::nextId_ = 1;

Order::Order(const std::string& customer, const OrderStatus& status, const std::string& reg):
    id_(nextId_),customer_(customer),status_(status),totalDiscount_(0),isDeliveryFree_(false),
    region_(reg),totalPrice_(0){
    nextId_ += 1;

    const auto now = std::chrono::system_clock::now();
    const std::time_t time = std::chrono::system_clock::to_time_t(now);
    std::ostringstream timestamp;
    timestamp << std::put_time(std::localtime(&time), "%Y-%m-%dT%H:%M:%S");
    createdAt_ = timestamp.str();
}

Order::Order(int id, const std::string& customer, const OrderStatus& status,
    const std::string& reg, const std::string& createdAt):
    id_(id),customer_(customer),createdAt_(createdAt),status_(status),totalDiscount_(0),
    isDeliveryFree_(false),region_(reg),totalPrice_(0){
        if(id_ >= nextId_){
            nextId_ = id_ + 1;
        }
    }

void Order::addItem(const std::shared_ptr<Product>& item, int quantity){
    if(item == nullptr){
        throw std::invalid_argument("Order::addItem: item is null");
    }
    if(quantity <= 0){
        throw std::invalid_argument("Order::addItem: quatity must be positive");
    }

    auto it = std::find(items_.begin(), items_.end(), item);
    if(it != items_.end()){
        std::size_t index = static_cast<std::size_t>(std::distance(items_.begin(), it));
        itemQuantities_[index] += quantity;
    }
    else{
        items_.push_back(item);
        itemQuantities_.push_back(quantity);
    }
    
    totalPrice_ += (item->getPrice().getValue())*quantity;
}

void Order::removeItem(const std::shared_ptr<Product>& item){
    auto it = std::find(items_.begin(),items_.end(), item);
    std::size_t index = static_cast<std::size_t>(std::distance(items_.begin(), it));
    if(it == items_.end()){
        throw std::invalid_argument("Order::removeItem: item not found in order");
    }
    else{
        totalPrice_ -= (item->getPrice().getValue())*itemQuantities_[index];
        items_.erase(it);
        itemQuantities_.erase(itemQuantities_.begin() + index);
    }
}

double Order::getTotalWeight() const{
    double total = 0;
    for(std::size_t idx = 0; idx < items_.size(); idx += 1){
        total += (items_[idx]->getWeight().getValue())*itemQuantities_[idx];
    }
    return total;
}

int Order::getTotalPrice() const{
    if((deliveryType_ != nullptr) &&(isDeliveryFree_ == false)){
        if((totalPrice_ + (deliveryType_->getCost(*this)) - totalDiscount_) < 0){
            return 0;
        }
        return totalPrice_ + (deliveryType_->getCost(*this)) - totalDiscount_;
    }
    if(totalPrice_ - totalDiscount_ < 0){ return 0; }
    return totalPrice_ - totalDiscount_;
}

void Order::setStatus(const OrderStatus& newStatus){
    if(newStatus == status_){
        return;
    }
    OrderEvent event (id_, status_, newStatus);
    status_ = newStatus;
    this->notify(event);
}

const std::vector<std::shared_ptr<Product>>& Order::getItems()const{
    return items_;
}

void Order::applyDiscount(const std::shared_ptr<Discount>& discount){
    if(discount == nullptr){
        throw std::invalid_argument("Order::applyDiscount: discount is null");
    }
    discount->apply(*this);
    discounts_.push_back(discount);
}

void Order::setDelivery(const std::shared_ptr<Delivery>& newDelivery){
    if(newDelivery == nullptr){
        throw std::invalid_argument("Order::setDelivery: delivery is null");
    }
    deliveryType_ = newDelivery;
}

void Order::addDiscountAmount(int amount){
    if(amount<0){
        throw std::invalid_argument("Order::addDiscountAmount: amount is negative");
    }
    else{
        totalDiscount_ += amount;
    }
}

void Order::setFreeDelivery(){
    isDeliveryFree_ = true;
}

const std::string& Order::getRegion() const{
    return region_;
}

void Order::setRegion(const std::string& newRegion){
    region_ = newRegion;
}

int Order::getId() const{
    return id_;
}

const std::string& Order::getCustomer() const{
    return customer_;
}

const std::string& Order::getCreatedAt() const{
    return createdAt_;
}

OrderStatus Order::getStatus() const{
    return status_;
}

const std::shared_ptr<Delivery>& Order::getDelivery() const{
    return deliveryType_;
}

int Order::getItemQuantity(const std::shared_ptr<Product>& item) const{
    if(item == nullptr){
        throw std::invalid_argument("Order::getItemQuantity: item is null");
    }
    auto it = std::find(items_.begin(), items_.end(), item);
    if(it == items_.end()){
        throw std::logic_error("This item is not in order");
    }

    std::size_t index = static_cast<std::size_t>(std::distance(items_.begin(), it));
    return itemQuantities_[index];
}

const std::vector<std::shared_ptr<Discount>>& Order::getDiscounts() const{
    return discounts_;
}

Order& operator+(Order& order, const Discount& discount){
    discount.apply(order);
    return order;
}

Order& operator<<(Delivery& delivery, Order& order){
    order.setDelivery(delivery.shared_from_this());
    return order;
}

std::ostream& operator<<(std::ostream& os, const Order& order){
    os << "Id: " << order.getId() << " клиент: " << order.getCustomer() << " статус: "
    << statusToString(order.getStatus()) << " сумма: " << order.getTotalPrice() << " вес: "
    << order.getTotalWeight() << " регион: " << order.getRegion() << "\n";
    return os;
}