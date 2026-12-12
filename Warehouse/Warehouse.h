#pragma once

#include"Product.h"

#include<memory>
#include<unordered_map>
#include<ostream>
#include<vector>

class ILogger;
class ProductData;

class Warehouse{
    private:
    static int nextId_;
    int id_;
    std::unordered_map<int, std::shared_ptr<Product>> products_;
    std::shared_ptr<ILogger> logger_;

    friend class ShopFacade;

    public:
    ~Warehouse() = default;
    Warehouse(std::shared_ptr<ILogger>);
    Warehouse(int id, std::shared_ptr<ILogger> logger);
    int getId() const;
    void addProduct(std::shared_ptr<Product> product);
    void removeProduct(int id);
    std::shared_ptr<Product> findById(int id);
    void changePrice(int id, int newPrice);
    void changeQuantity(int id, int delta);
    void moveProduct(int id, Warehouse& other);
    void listProducts();
    const std::unordered_map<int, std::shared_ptr<Product>>& getProducts() const;

    friend std::ostream& operator<<(std::ostream& os, const Warehouse& warehouse);
};

std::ostream& operator<<(std::ostream& os, const Warehouse& warehouse);