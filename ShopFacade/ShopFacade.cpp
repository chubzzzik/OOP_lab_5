#include<ShopFacade.h>
#include"ProductFactory.h"
#include"Warehouse.h"
#include"ShopMediator.h"
#include"Command.h"
#include"CommandHistory.h"
#include"Handler.h"
#include"LogEvent.h"
#include"LoggingProxy.h"

#include<memory>
#include<string>
#include<vector>
#include<stdexcept>
#include<algorithm>

ShopFacade::ShopFacade(std::shared_ptr<Warehouse> warehouse, std::shared_ptr<ShopMediator> mediator,
        std::shared_ptr<CommandHistory> history, std::shared_ptr<LoggingProxy> logger):
        warehouse_(warehouse), mediator_(mediator), history_(history), logger_(logger){
            if(warehouse == nullptr){
                throw std::invalid_argument("This Warehouse does not exist");
            }
            if(mediator == nullptr){
                throw std::invalid_argument("This Mediator does not exist");
            }
            if(history == nullptr){
                throw std::invalid_argument("This Command history does not exist");
            }
            if(logger == nullptr){
                throw std::invalid_argument("This logger does not exist");
            }

            warehouses_.emplace(warehouse->getId(), warehouse);
        }

void ShopFacade::addProduct(const std::string& type, const std::string& name, int price, double weight,
    int quantity){
        ProductFactory factory;
        std::shared_ptr<Product> product = factory.createProduct(type, name, price, weight, quantity);
        warehouse_->addProduct(product);
}

void ShopFacade::changePrice(int productId, int newPrice){
    warehouse_->changePrice(productId, newPrice);
}

void ShopFacade::changeQuantity(int productId, int amount){
    warehouse_->changeQuantity(productId, amount);
}

void ShopFacade::moveProduct(int productId, int targetWarehouseId){
    auto it = warehouses_.find(targetWarehouseId);
    if(it == warehouses_.end()){
        throw std::invalid_argument("This Warehouse id does not exist");
    }
    warehouse_->moveProduct(productId, *(it->second));
}

void ShopFacade::removeProduct(int productId){
    mediator_->onProductRemoved(productId);
    warehouse_->removeProduct(productId);
}

void ShopFacade::listProducts(){
    warehouse_->listProducts();
}

int ShopFacade::createOrder(const std::string& customer, const std::vector<std::shared_ptr<Product>>& items,
    const std::shared_ptr<Delivery>& deliveryType, const std::string& region){
        return mediator_->createOrder(customer, items, deliveryType, region);
}

void ShopFacade::cancelOrder(int orderId){
    mediator_->cancelOrder(orderId);
}

void ShopFacade::confirmPayment(int orderId){
    mediator_->confirmPayment(orderId);
}

void ShopFacade::shipOrder(int orderId){
    mediator_->shipOrder(orderId);
}

void ShopFacade::listOrders(){
    mediator_->listOrders();
}

void ShopFacade::getStatistics(){
    mediator_->getStatistics();
}

void ShopFacade::executeCommand(std::shared_ptr<Command> command){
    if(command == nullptr){
        throw std::invalid_argument("This Command does not exist");
    }
    command->execute();
    history_->push(command);
}

void ShopFacade::processInput(const std::string& input){
    if(inputHandler_ == nullptr){
        throw std::logic_error("Handler is not picked yet");
    }
    const std::string command = input.substr(0, input.find(' '));
    const bool isLoggingConfiguration = command == "set_logger" || command == "set_format";
    if(!isLoggingConfiguration){
        LogEvent event(LogLevel::INFO, "USER", input);
        logger_->log(event);
    }
    try{
        if(!inputHandler_->handle(input)){
            throw std::invalid_argument("Unknown command");
        }
    }
    catch(const std::exception& error){
        LogEvent event(LogLevel::ERROR, "ERROR", error.what());
        logger_->log(event);
        throw;
    }
}

void ShopFacade::addWarehouse(std::shared_ptr<Warehouse> warehouse){
    if(warehouse == nullptr){
        throw std::invalid_argument("This Warehouse does not exist");
    }
    auto it = warehouses_.find(warehouse->getId());
    if(it != warehouses_.end()){
        throw std::logic_error("This Warehouse already added");
    }
    warehouses_.emplace(warehouse->getId(), warehouse);
}

std::shared_ptr<Product> ShopFacade::getProductById(int id){
    return warehouse_->findById(id);
}

void ShopFacade::setInputHandler(std::shared_ptr<Handler> handler){
    if(handler == nullptr){
        throw std::invalid_argument("This Handler doe not exist");
    }
    inputHandler_ = handler;
}

void ShopFacade::setLogger(const std::string& input, const std::string& fileName){
    logger_->setLoggerFromString(input, fileName);
}

void ShopFacade::setFormat(const std::string& input){
    logger_->setFormatterFromString(input);
}