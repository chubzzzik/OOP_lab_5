#include"Warehouse.h"
#include"Product.h"
#include"Attributes.h"
#include"ILogger.h"
#include"LogEvent.h"
#include"ProductData.h"

#include<memory>
#include<unordered_map>
#include<stdexcept>
#include<iostream>
#include<sstream>
#include<vector>

const std::string WAREHOUSE = "WAREHOUSE";

int Warehouse::nextId_ = 1;

Warehouse::Warehouse(std::shared_ptr<ILogger> logger) : id_(nextId_), logger_(logger){
    if(logger == nullptr){
        throw std::invalid_argument("This logger does not exist");
    }
    nextId_++;
}

Warehouse::Warehouse(int id, std::shared_ptr<ILogger> logger) : id_(id), logger_(logger){
    if(logger == nullptr){
        throw std::invalid_argument("This logger does not exist");
    }
    if(id_ >= nextId_){
        nextId_ = id_ + 1;
    }
}

int Warehouse::getId() const{
    return id_;
}

void Warehouse::addProduct(std::shared_ptr<Product> product){
    if(product == nullptr){
        throw std::invalid_argument("This product does not exist");
    }
    auto t = product->getId();
    for(auto& it : products_){
        if(it.first == t){ throw std::invalid_argument("This product is already in Warehouse");}
    }
    products_.emplace(product->getId(), product);

    LogEvent event(LogLevel::INFO, WAREHOUSE, "Product #"
        + std::to_string(product->getId()) + " added to Warehouse");
        logger_->log(event);
    
}

void Warehouse::removeProduct(int id){
    auto it = products_.find(id);
    if(it == products_.end()){
        throw std::invalid_argument("Product with this id does not exist");
    }
    products_.erase(it);

    LogEvent event(LogLevel::INFO, WAREHOUSE, "Product #"
        + std::to_string(id) + " removed from Warehouse");
        logger_->log(event);
}

std::shared_ptr<Product> Warehouse::findById(int id){
    auto it = products_.find(id);
    if(it == products_.end()){
        throw std::invalid_argument("Product with this id does not exist");
    }
    return it->second;
}

void Warehouse::changePrice(int id, int newPrice){
    auto it = products_.find(id);
    if(it == products_.end()){
        throw std::invalid_argument("Product with this id does not exist");
    }
    int oldPrice = it->second->getPrice().getValue();
    it->second->changePrice(newPrice);

    LogEvent event(LogLevel::INFO, "PRICE", "Product #"
        + std::to_string(id) + " changed price from " + std::to_string(oldPrice) +
        " to " + std::to_string(newPrice));
        logger_->log(event);

}

void Warehouse::changeQuantity(int id, int delta){
    auto it = products_.find(id);
    if(it == products_.end()){
        throw std::invalid_argument("Product with this id does not exist");
    }
    it->second->changeQuantity(delta);

    LogEvent event(LogLevel::INFO, WAREHOUSE, "Product #"
        + std::to_string(id) + " changed quantity on " + std::to_string(delta) +
        ", new quantity = " + std::to_string(it->second->getQuantity().getValue()));
        logger_->log(event);

}

void Warehouse::moveProduct(int id, Warehouse& other){
    auto it = products_.find(id);
    if(it == products_.end()){
        throw std::invalid_argument("Product with this id does not exist");
    }
    if(this == &other){
        throw std::invalid_argument("You cannot move product to the same Warehouse");
    }
    other.addProduct(it->second);
    products_.erase(it);

    LogEvent event(LogLevel::INFO, WAREHOUSE, "Product #"
        + std::to_string(id) + " moved from Warehouse #" + std::to_string(this->getId()) +
        " to Warehouse #" + std::to_string(other.getId()));
        logger_->log(event);
}

void Warehouse::listProducts(){
    std::ostringstream output;
    output << *this;
    std::string text = output.str();
    if(!text.empty() && text.back() == '\n'){
        text.pop_back();
    }

    std::cout << text << "\n";
    LogEvent event(LogLevel::INFO, WAREHOUSE, text);
    logger_->log(event);
}

const std::unordered_map<int, std::shared_ptr<Product>>& Warehouse::getProducts() const{
    return products_;
}

std::ostream& operator<<(std::ostream& os, const Warehouse& warehouse){
    os << "Warehouse id: " << warehouse.getId() << "\n";
    for(auto& t : warehouse.products_){
        os << *(t.second);
    }
    return os;
}