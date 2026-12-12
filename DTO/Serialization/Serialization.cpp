#include"Serialization.h"

#include"ProductData.h"
#include"JsonParser.h"

#include<string>
#include<sstream>
#include<iomanip>
#include<limits>
#include<stdexcept>
#include<cmath>
#include<vector>

namespace{
std::string escapeJsonString(const std::string& value){
    std::ostringstream output;
    for(unsigned char character : value){
        switch(character){
            case '"': output << "\\\""; break;
            case '\\': output << "\\\\"; break;
            case '\b': output << "\\b"; break;
            case '\f': output << "\\f"; break;
            case '\n': output << "\\n"; break;
            case '\r': output << "\\r"; break;
            case '\t': output << "\\t"; break;
            default:
                if(character < 0x20){
                    output << "\\u00" << std::hex << std::uppercase
                        << std::setw(2) << std::setfill('0')
                        << static_cast<int>(character) << std::dec;
                }
                else{
                    output << static_cast<char>(character);
                }
        }
    }
    return output.str();
}
}

std::string ProductDataSerializator(const ProductData& data){
    std::ostringstream output;
    output << "{\"id\":" << data.id
        << ",\"name\":\"" << escapeJsonString(data.name) << "\""
        << ",\"category\":\"" << escapeJsonString(data.category) << "\""
        << ",\"price\":" << data.price
        << ",\"weight\":" << std::setprecision(std::numeric_limits<double>::max_digits10)
        << data.weight
        << ",\"quantity\":" << data.quantity << "}";
    return output.str();
}

namespace{
template<typename T, typename Serializer>
std::string serializeArray(const std::vector<T>& items, Serializer serializer){
    std::ostringstream output;
    output << "[";
    for(std::size_t index = 0; index < items.size(); index++){
        if(index != 0){
            output << ",";
        }
        output << serializer(items[index]);
    }
    output << "]";
    return output.str();
}
}

std::string WarehouseStockDataSerializator(const WarehouseStockData& data){
    std::ostringstream output;
    output << "{\"warehouseId\":" << data.warehouseId
        << ",\"productId\":" << data.productId
        << ",\"quantity\":" << data.quantity << "}";
    return output.str();
}

std::string OrderItemDataSerializator(const OrderItemData& data){
    std::ostringstream output;
    output << "{\"productId\":" << data.productId
        << ",\"quantity\":" << data.quantity
        << ",\"priceAtOrder\":" << data.priceAtOrder << "}";
    return output.str();
}

std::string OrderDataSerializator(const OrderData& data){
    std::ostringstream output;
    output << "{\"id\":" << data.id
        << ",\"customer\":\"" << escapeJsonString(data.customer) << "\""
        << ",\"items\":" << serializeArray(data.items, OrderItemDataSerializator)
        << ",\"status\":\"" << escapeJsonString(data.status) << "\""
        << ",\"deliveryType\":\"" << escapeJsonString(data.deliveryType) << "\""
        << ",\"appliedDiscounts\":[";

    for(std::size_t index = 0; index < data.appliedDiscounts.size(); index++){
        if(index != 0){
            output << ",";
        }
        output << "\"" << escapeJsonString(data.appliedDiscounts[index]) << "\"";
    }

    output << "],\"createdAt\":\"" << escapeJsonString(data.createdAt) << "\"}";
    return output.str();
}

std::string ShopSettingsDataSerializator(const ShopSettingsData& data){
    std::ostringstream output;
    output << "{\"maxActiveOrders\":" << data.maxActiveOrders
        << ",\"warehouseLoadLimit\":" << data.warehouseLoadLimit
        << ",\"defaultDeliveryType\":\"" << escapeJsonString(data.defaultDeliveryType) << "\""
        << ",\"region\":\"" << escapeJsonString(data.region) << "\"}";
    return output.str();
}

std::string ShopMementoSerializator(const ShopMemento& memento){
    std::ostringstream output;
    output << "{\"productsData\":"
        << serializeArray(memento.getProductData(), ProductDataSerializator)
        << ",\"warehouseStock\":"
        << serializeArray(memento.getWarehouseStock(), WarehouseStockDataSerializator)
        << ",\"ordersData\":"
        << serializeArray(memento.getOrdersData(), OrderDataSerializator)
        << ",\"shopSettings\":" << ShopSettingsDataSerializator(memento.getShopSettings())
        << "}";
    return output.str();
}


namespace{
const JsonValue& requiredField(const JsonValue& object, const std::string& name){
    if(object.type != JsonValue::Type::Object){
        throw std::runtime_error("Expected JSON object");
    }
    const auto field = object.objectValue.find(name);
    if(field == object.objectValue.end()){
        throw std::runtime_error("Missing required JSON field: " + name);
    }
    return field->second;
}

int jsonInt(const JsonValue& value, const std::string& fieldName){
    if(value.type != JsonValue::Type::Number){
        throw std::runtime_error("JSON field must be an integer: " + fieldName);
    }
    try{
        std::size_t parsedCharacters = 0;
        const long long parsed = std::stoll(value.text, &parsedCharacters);
        if(parsedCharacters != value.text.size() ||
            parsed < std::numeric_limits<int>::min() ||
            parsed > std::numeric_limits<int>::max()){
            throw std::runtime_error("JSON field must be an integer: " + fieldName);
        }
        return static_cast<int>(parsed);
    }
    catch(const std::exception&){
        throw std::runtime_error("JSON field must be an integer: " + fieldName);
    }
}

double jsonDouble(const JsonValue& value, const std::string& fieldName){
    if(value.type != JsonValue::Type::Number){
        throw std::runtime_error("JSON field must be a number: " + fieldName);
    }
    try{
        std::size_t parsedCharacters = 0;
        const double parsed = std::stod(value.text, &parsedCharacters);
        if(parsedCharacters != value.text.size() || !std::isfinite(parsed)){
            throw std::runtime_error("JSON field must be a finite number: " + fieldName);
        }
        return parsed;
    }
    catch(const std::exception&){
        throw std::runtime_error("JSON field must be a finite number: " + fieldName);
    }
}

const std::string& jsonString(const JsonValue& value, const std::string& fieldName){
    if(value.type != JsonValue::Type::String){
        throw std::runtime_error("JSON field must be a string: " + fieldName);
    }
    return value.text;
}

const std::vector<JsonValue>& jsonArray(const JsonValue& value, const std::string& fieldName){
    if(value.type != JsonValue::Type::Array){
        throw std::runtime_error("JSON field must be an array: " + fieldName);
    }
    return value.arrayValue;
}

ProductData productFromJson(const JsonValue& value){
    ProductData data;
    data.id = jsonInt(requiredField(value, "id"), "id");
    data.name = jsonString(requiredField(value, "name"), "name");
    data.category = jsonString(requiredField(value, "category"), "category");
    data.price = jsonInt(requiredField(value, "price"), "price");
    data.weight = jsonDouble(requiredField(value, "weight"), "weight");
    data.quantity = jsonInt(requiredField(value, "quantity"), "quantity");
    return data;
}

WarehouseStockData warehouseStockFromJson(const JsonValue& value){
    WarehouseStockData data;
    data.warehouseId = jsonInt(requiredField(value, "warehouseId"), "warehouseId");
    data.productId = jsonInt(requiredField(value, "productId"), "productId");
    data.quantity = jsonInt(requiredField(value, "quantity"), "quantity");
    return data;
}

OrderItemData orderItemFromJson(const JsonValue& value){
    OrderItemData data;
    data.productId = jsonInt(requiredField(value, "productId"), "productId");
    data.quantity = jsonInt(requiredField(value, "quantity"), "quantity");
    data.priceAtOrder = jsonInt(requiredField(value, "priceAtOrder"), "priceAtOrder");
    return data;
}

OrderData orderFromJson(const JsonValue& value){
    OrderData data;
    data.id = jsonInt(requiredField(value, "id"), "id");
    data.customer = jsonString(requiredField(value, "customer"), "customer");
    for(const JsonValue& item : jsonArray(requiredField(value, "items"), "items")){
        data.items.push_back(orderItemFromJson(item));
    }
    data.status = jsonString(requiredField(value, "status"), "status");
    data.deliveryType = jsonString(requiredField(value, "deliveryType"), "deliveryType");
    for(const JsonValue& discount : jsonArray(requiredField(value, "appliedDiscounts"),
        "appliedDiscounts")){
        data.appliedDiscounts.push_back(jsonString(discount, "appliedDiscounts"));
    }
    data.createdAt = jsonString(requiredField(value, "createdAt"), "createdAt");
    return data;
}

ShopSettingsData shopSettingsFromJson(const JsonValue& value){
    ShopSettingsData data;
    data.maxActiveOrders = jsonInt(requiredField(value, "maxActiveOrders"), "maxActiveOrders");
    data.warehouseLoadLimit = jsonInt(requiredField(value, "warehouseLoadLimit"),
        "warehouseLoadLimit");
    data.defaultDeliveryType = jsonString(requiredField(value, "defaultDeliveryType"),
        "defaultDeliveryType");
    data.region = jsonString(requiredField(value, "region"), "region");
    return data;
}
}

ProductData ProductDataDeserializator(const std::string& json){
    return productFromJson(parseJson(json));
}

WarehouseStockData WarehouseStockDataDeserializator(const std::string& json){
    return warehouseStockFromJson(parseJson(json));
}

OrderItemData OrderItemDataDeserializator(const std::string& json){
    return orderItemFromJson(parseJson(json));
}

OrderData OrderDataDeserializator(const std::string& json){
    return orderFromJson(parseJson(json));
}

ShopSettingsData ShopSettingsDataDeserializator(const std::string& json){
    return shopSettingsFromJson(parseJson(json));
}

ShopMemento ShopMementoDeserializator(const std::string& json,
    int version, std::uint32_t checksum){
    if(version != 1){
        throw std::runtime_error("Unsupported memento version");
    }

    const JsonValue root = parseJson(json);
    if(root.type != JsonValue::Type::Object){
        throw std::runtime_error("ShopMemento JSON root must be an object");
    }

    std::vector<ProductData> products;
    for(const JsonValue& value : jsonArray(requiredField(root, "productsData"), "productsData")){
        products.push_back(productFromJson(value));
    }

    std::vector<WarehouseStockData> stock;
    for(const JsonValue& value : jsonArray(requiredField(root, "warehouseStock"), "warehouseStock")){
        stock.push_back(warehouseStockFromJson(value));
    }

    std::vector<OrderData> orders;
    for(const JsonValue& value : jsonArray(requiredField(root, "ordersData"), "ordersData")){
        orders.push_back(orderFromJson(value));
    }

    const ShopSettingsData settings = shopSettingsFromJson(requiredField(root, "shopSettings"));
    return ShopMemento(products, stock, orders, settings, version, checksum);
}
