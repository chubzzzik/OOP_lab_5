#include<ShopFacade.h>
#include"ProductFactory.h"
#include"Warehouse.h"
#include"ShopMediator.h"
#include"Command.h"
#include"CommandHistory.h"
#include"Handler.h"
#include"LogEvent.h"
#include"LoggingProxy.h"
#include"ShopMemento.h"
#include"ProductData.h"
#include"Order.h"
#include"OrderItemData.h"
#include"OrderStatus.h"
#include"OrderManager.h"
#include"Attributes.h"
#include"DeliveryService.h"
#include"PaymentSystem.h"
#include"DeliveryProxy.h"
#include"CourierDelivery.h"
#include"PostDelivery.h"
#include"PickupDelivery.h"
#include"PercentDiscount.h"
#include"CashDiscount.h"
#include"FreeDeliveryDiscount.h"
#include"ShopSettingsData.h"
#include"ShopSaver.h"
#include"ShopLoader.h"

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

void ShopFacade::activateDiscount(const std::string& discountType, int value){
    if(discountType != "percent" || value != 10){
        throw std::invalid_argument("Only percent 10 discount is supported");
    }

    std::shared_ptr<Order> latestOrder;
    for(const auto& entry : mediator_->getOrders()){
        const auto& order = entry.second;
        if((order->getStatus() == OrderStatus::Pending || order->getStatus() == OrderStatus::Paid) &&
            (latestOrder == nullptr || order->getId() > latestOrder->getId())){
            latestOrder = order;
        }
    }

    if(latestOrder == nullptr){
        throw std::logic_error("There is no active order");
    }
    latestOrder->applyDiscount(std::make_shared<PercentDiscount>());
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

void ShopFacade::saveShop(const std::string& filename){
    ShopSaver saver;
    saver.save(*this, filename);
    logger_->log(LogEvent(LogLevel::INFO, "SAVE", "Shop saved to " + filename));
}

void ShopFacade::loadShop(const std::string& filename){
    ShopLoader loader;
    ShopMemento memento = loader.load(filename);
    restore(memento);
    logger_->log(LogEvent(LogLevel::INFO, "LOAD", "Shop loaded from " + filename));
}

ShopMemento ShopFacade::createMemento() const{
    std::vector<ProductData> productData;
    for(auto t : warehouses_){
        for(auto k : t.second->getProducts()){
            ProductData product;
            product.id = k.second->getId();
            product.category = k.second->getCategory();
            product.name = k.second->getName();
            product.price = k.second->getPrice().getValue();
            product.weight = k.second->getWeight().getValue();
            product.quantity = k.second->getQuantity().getValue();
            productData.push_back(product);
        }
    }


    std::vector<WarehouseStockData> warehouseStockData;
    for(auto t : warehouses_){
        for(auto k : t.second->getProducts()){
            WarehouseStockData warehouse;
            warehouse.warehouseId = t.second->getId();
            warehouse.productId = k.second->getId();
            warehouse.quantity = k.second->getQuantity().getValue();
            warehouseStockData.push_back(warehouse);
        }
    }


    std::vector<OrderData> orderData;
    for(auto t : mediator_->getOrders()){
        OrderData order;
        order.id = t.second->getId();
        order.customer = t.second->getCustomer();

        for(auto k : t.second->getItems()){
            OrderItemData orderItem;
            orderItem.productId = k->getId();
            orderItem.quantity = t.second->getItemQuantity(k);
            orderItem.priceAtOrder = k->getPrice().getValue();
            order.items.push_back(orderItem);
        }

        order.status = statusToString(t.second->getStatus());

        if(t.second->getDelivery() == nullptr){
            order.deliveryType = "none";
        }
        else{
            order.deliveryType = t.second->getDelivery()->getType();
        }
        
        for(auto disc : t.second->getDiscounts()){
            order.appliedDiscounts.push_back(disc->getType());
        }
        order.createdAt = t.second->getCreatedAt();
        orderData.push_back(order);
    }


    ShopSettingsData shopSettings;
    shopSettings.maxActiveOrders = 6767;
    shopSettings.warehouseLoadLimit = 525252;
    shopSettings.defaultDeliveryType = "none";
    shopSettings.region = "Russia";

    ShopMemento memento(productData, warehouseStockData, orderData, shopSettings, 1, 0);
    return memento;
}

void ShopFacade::restore(const ShopMemento& memento){
    if(memento.getVersion() != 1){
        throw std::invalid_argument("Unsupported memento version");
    }

    const int previousProductNextId = Product::nextId_;
    const int previousWarehouseNextId = Warehouse::nextId_;
    const int previousOrderNextId = Order::nextId_;

    try{
        std::unordered_map<int, std::shared_ptr<Product>> restoredProducts;
        for(const auto& data : memento.getProductData()){
            if(data.id <= 0 || restoredProducts.find(data.id) != restoredProducts.end()){
                throw std::invalid_argument("Invalid restored product id");
            }

            auto product = std::make_shared<Product>(data.id, data.category, data.name,
                Price(data.price), Weight(data.weight), Quantity(data.quantity));
            restoredProducts.emplace(data.id, product);
        }

        std::unordered_map<int, std::shared_ptr<Warehouse>> restoredWarehouses;
        std::unordered_map<int, int> restoredProductLocations;
        for(const auto& stock : memento.getWarehouseStock()){
            if(stock.warehouseId <= 0){
                throw std::invalid_argument("Invalid restored warehouse id");
            }

            auto product = restoredProducts.find(stock.productId);
            if(product == restoredProducts.end()){
                throw std::invalid_argument("Restored stock references unknown product");
            }
            if(restoredProductLocations.find(stock.productId) != restoredProductLocations.end()){
                throw std::invalid_argument("Restored product is assigned to multiple warehouses");
            }
            if(product->second->getQuantity().getValue() != stock.quantity){
                throw std::invalid_argument("Restored product quantity does not match stock");
            }

            auto warehouse = restoredWarehouses.find(stock.warehouseId);
            if(warehouse == restoredWarehouses.end()){
                auto newWarehouse = std::make_shared<Warehouse>(stock.warehouseId, logger_);
                warehouse = restoredWarehouses.emplace(stock.warehouseId, newWarehouse).first;
            }

            warehouse->second->addProduct(product->second);
            restoredProductLocations.emplace(stock.productId, stock.warehouseId);
        }

        if(restoredProductLocations.size() != restoredProducts.size()){
            throw std::invalid_argument("Not all restored products have warehouse stock");
        }

        const int mainWarehouseId = warehouse_->getId();
        if(restoredWarehouses.empty()){
            restoredWarehouses.emplace(mainWarehouseId,
                std::make_shared<Warehouse>(mainWarehouseId, logger_));
        }

        auto mainWarehouse = restoredWarehouses.find(mainWarehouseId);
        if(mainWarehouse == restoredWarehouses.end()){
            mainWarehouse = restoredWarehouses.begin();
        }
        auto restoredMainWarehouse = mainWarehouse->second;

        const ShopSettingsData settings = memento.getShopSettings();
        std::unordered_map<int, std::shared_ptr<Order>> restoredOrders;
        for(const auto& data : memento.getOrdersData()){
            if(data.id <= 0 || restoredOrders.find(data.id) != restoredOrders.end()){
                throw std::invalid_argument("Invalid restored order id");
            }

            OrderStatus status;
            if(data.status == "Pending"){
                status = OrderStatus::Pending;
            }
            else if(data.status == "Paid"){
                status = OrderStatus::Paid;
            }
            else if(data.status == "Shipped"){
                status = OrderStatus::Shipped;
            }
            else if(data.status == "Delivered"){
                status = OrderStatus::Delivered;
            }
            else if(data.status == "Cancelled"){
                status = OrderStatus::Cancelled;
            }
            else{
                throw std::invalid_argument("Unknown restored order status");
            }

            auto order = std::make_shared<Order>(data.id, data.customer, status,
                settings.region, data.createdAt);

            for(const auto& item : data.items){
                auto product = restoredProducts.find(item.productId);
                if(product == restoredProducts.end()){
                    throw std::invalid_argument("Restored order references unknown product");
                }
                order->addItem(product->second, item.quantity);
            }

            if(data.deliveryType != "none"){
                std::shared_ptr<Delivery> delivery;
                if(data.deliveryType == "courier"){
                    delivery = std::make_shared<CourierDelivery>();
                }
                else if(data.deliveryType == "post"){
                    delivery = std::make_shared<PostDelivery>();
                }
                else if(data.deliveryType == "pickup"){
                    delivery = std::make_shared<PickupDelivery>();
                }
                else{
                    throw std::invalid_argument("Unknown restored delivery type");
                }

                order->setDelivery(std::make_shared<DeliveryProxy>(delivery, settings.region));
            }

            for(const auto& discountType : data.appliedDiscounts){
                std::shared_ptr<Discount> discount;
                if(discountType == "percent"){
                    discount = std::make_shared<PercentDiscount>();
                }
                else if(discountType == "cash"){
                    discount = std::make_shared<CashDiscount>();
                }
                else if(discountType == "free_delivery"){
                    discount = std::make_shared<FreeDeliveryDiscount>();
                }
                else{
                    throw std::invalid_argument("Unknown restored discount type");
                }
                order->applyDiscount(discount);
            }

            restoredOrders.emplace(data.id, order);
        }

        auto restoredOrderManager = std::make_shared<OrderManager>(logger_);
        restoredOrderManager->restoreOrders(restoredOrders);
        auto restoredDeliveryService = std::make_shared<DeliveryService>(67, 67, 67, logger_);
        auto restoredPaymentSystem = std::make_shared<PaymentSystem>(1000000);
        auto restoredMediator = std::make_shared<ShopMediator>(restoredMainWarehouse,
            restoredOrderManager, restoredDeliveryService, restoredPaymentSystem);

        warehouse_ = restoredMainWarehouse;
        mediator_ = restoredMediator;
        warehouses_.swap(restoredWarehouses);
    }
    catch(...){
        Product::nextId_ = previousProductNextId;
        Warehouse::nextId_ = previousWarehouseNextId;
        Order::nextId_ = previousOrderNextId;
        throw;
    }
}