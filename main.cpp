#include"Warehouse.h"
#include"OrderManager.h"
#include"DeliveryService.h"
#include"PaymentSystem.h"
#include"ShopMediator.h"
#include"CommandHistory.h"
#include"ShopFacade.h"
#include"AddProductHandler.h"
#include"ChangePriceHandler.h"
#include"ChangeQuantityHandler.h"
#include"RemoveProductHandler.h"
#include"MoveProductHandler.h"
#include"CreateOrderHandler.h"
#include"ShowProductsHandler.h"
#include"CancelOrderHandler.h"
#include"ConfirmPaymentHandler.h"
#include"ShipOrderHandler.h"
#include"ShowOrdersHandler.h"
#include"ShowStatisticsHandler.h"
#include"SetLoggerHandler.h"
#include"SetFormatHandler.h"
#include"SaveShopHandler.h"
#include"LoadShopHandler.h"
#include"ActivateDiscountHandler.h"
#include"HelpHandler.h"
#include"LoggingProxy.h"
#include"ConsoleLogger.h"

#include<cstdlib>
#include<fstream>
#include<sstream>
#include<initializer_list>
#include<iostream>
#include<memory>
#include<stdexcept>
#include<string>
#include<utility>

void runScenario(const std::shared_ptr<ShopFacade>& facade, const std::string& title,
        std::initializer_list<const char*> commands){
    std::cout << "\n=== " << title << " ===\n";
    for(const char* command : commands){
        std::cout << "> " << command << "\n";
        try{
            facade->processInput(command);
        }
        catch(const std::exception&){
            // ошибка уже в логере через processInput
        }
    }
}

void corruptSaveFile(const std::string& filename){
    std::ifstream input(filename, std::ios::binary);
    if(!input.is_open()){
        throw std::runtime_error("Cannot open save file for corruption");
    }

    std::ostringstream contentStream;
    contentStream << input.rdbuf();
    std::string content = contentStream.str();
    input.close();

    const std::size_t jsonPosition = content.find('{');
    if(jsonPosition == std::string::npos){
        throw std::runtime_error("Save file has no JSON body");
    }
    content[jsonPosition] = '[';

    std::ofstream output(filename, std::ios::binary | std::ios::trunc);
    if(!output.is_open()){
        throw std::runtime_error("Cannot rewrite corrupted save file");
    }
    output << content;
}

int main(){
    auto consoleLogger = std::make_unique<ConsoleLogger>();
    auto loggingProxy = std::make_shared<LoggingProxy>(std::move(consoleLogger));
    loggingProxy->setFormatterFromString("text");
    
    auto warehouse = std::make_shared<Warehouse>(loggingProxy);
    auto orderManager = std::make_shared<OrderManager>(loggingProxy);
    auto deliveryService = std::make_shared<DeliveryService>(67, 67, 67, loggingProxy);
    auto paymentSystem = std::make_shared<PaymentSystem>(1000000);
    auto shopMediator = std::make_shared<ShopMediator>
        (warehouse, orderManager, deliveryService, paymentSystem);

    auto commandHistory = std::make_shared<CommandHistory>();
    auto shopFacade = std::make_shared<ShopFacade>(warehouse, shopMediator,
        commandHistory,loggingProxy);

    auto addProductHandler = std::make_shared<AddProductHandler>(shopFacade);
    auto changePriceHandler = std::make_shared<ChangePriceHandler>(shopFacade);
    auto changeQuantityHandler = std::make_shared<ChangeQuantityHandler>(shopFacade);
    auto removeProductHandler = std::make_shared<RemoveProductHandler>(shopFacade);
    auto moveProductHandler = std::make_shared<MoveProductHandler>(shopFacade);
    auto createOrderHandler = std::make_shared<CreateOrderHandler>(shopFacade);
    auto showProductsHandler = std::make_shared<ShowProductsHandler>(shopFacade);
    auto cancelOrderHandler = std::make_shared<CancelOrderHandler>(shopFacade);
    auto confirmPaymentHandler = std::make_shared<ConfirmPaymentHandler>(shopFacade);
    auto shipOrderHandler = std::make_shared<ShipOrderHandler>(shopFacade);
    auto showOrdersHandler = std::make_shared<ShowOrdersHandler>(shopFacade);
    auto showStatisticsHandler = std::make_shared<ShowStatisticsHandler>(shopFacade);
    auto setLoggerHandler = std::make_shared<SetLoggerHandler>(shopFacade);
    auto setFormatHandler = std::make_shared<SetFormatHandler>(shopFacade);
    auto saveShopHandler = std::make_shared<SaveShopHandler>(shopFacade);
    auto loadShopHandler = std::make_shared<LoadShopHandler>(shopFacade);
    auto activateDiscountHandler = std::make_shared<ActivateDiscountHandler>(shopFacade);
    auto helpHandler = std::make_shared<HelpHandler>();

    addProductHandler->setNext(changePriceHandler)
        ->setNext(changeQuantityHandler)
        ->setNext(removeProductHandler)
        ->setNext(moveProductHandler)
        ->setNext(createOrderHandler)
        ->setNext(showProductsHandler)
        ->setNext(cancelOrderHandler)
        ->setNext(confirmPaymentHandler)
        ->setNext(shipOrderHandler)
        ->setNext(showOrdersHandler)
        ->setNext(showStatisticsHandler)
        ->setNext(setLoggerHandler)
        ->setNext(setFormatHandler)
        ->setNext(saveShopHandler)
        ->setNext(loadShopHandler)
        ->setNext(activateDiscountHandler)
        ->setNext(helpHandler);

    shopFacade->setInputHandler(addProductHandler);

    runScenario(shopFacade, "Сценарий 1: сохранение текущего состояния", {
        "add product Smartphone \"iPhone 15\" 100000 0.2 5",
        "create order \"Иван\" 1 courier Russia",
        "save shop1.sav"
    });

    runScenario(shopFacade, "Сценарий 2: загрузка сохранённого состояния", {
        "load shop1.sav",
        "show products",
        "show orders"
    });

    corruptSaveFile("shop1.sav");
    runScenario(shopFacade, "Сценарий 3: загрузка повреждённого файла", {
        "load shop1.sav"
    });

    runScenario(shopFacade, "Сценарий 4: сохранение и продолжение без перезапуска", {
        "save mid.sav",
        "change price 1 90000",
        "load mid.sav"
    });

    runScenario(shopFacade, "Сценарий 5: сохранение и восстановление активных скидок", {
        "activate discount percent 10",
        "save promo.sav",
        "load promo.sav",
        "show statistics"
    });

    std::cout << std::flush;
    std::cout << "Нажмите Enter, чтобы продолжить...";
    std::cin.get();
    std::system("cls");
    std::cout << "Интерактивный режим. Введите help для справки или exit для выхода.\n";
    std::string input;
    while(true){
        std::cout << "> ";
        if(!std::getline(std::cin, input) || input == "exit"){
            break;
        }
        if(input.empty()){
            continue;
        }
        std::system("cls");
        try{
            shopFacade->processInput(input);
        }
        catch(const std::exception& exception){
            std::cout << "Ошибка: " << exception.what() << "\n";
        }
        std::cout << "\nВведите help для справки или exit для выхода.\n";
    }

    return 0;
}