# Сохранение состояния магазина на C++

Лабораторная работа по ООП: добавление в консольный магазин сохранения и восстановления состояния с использованием паттерна «Снимок». Реализованы собственный JSON-сериализатор, проверка формата и контрольной суммы CRC32, команды `save` и `load`, логирование операций и пять демонстрационных сценариев. Сохранена архитектура предыдущих лабораторных работ.

![C++](https://img.shields.io/badge/C%2B%2B-17-blue)
![Формат](https://img.shields.io/badge/формат-JSON%20%2B%20CRC32-success)
![Сценарии](https://img.shields.io/badge/сценарии-5%2F5-brightgreen)

## Содержание

1. [Цель и задача](#цель-и-задача)
2. [Структура проекта](#структура-проекта)
3. [Сборка и запуск](#сборка-и-запуск)
4. [Архитектура и UML](#архитектура-и-uml)
5. [Паттерн «Снимок»](#паттерн-снимок)
6. [Модель сохраняемых данных](#модель-сохраняемых-данных)
7. [Формат файла сохранения](#формат-файла-сохранения)
8. [Сериализация и десериализация](#сериализация-и-десериализация)
9. [Проверка файла и CRC32](#проверка-файла-и-crc32)
10. [Сохранение и восстановление](#сохранение-и-восстановление)
11. [Безопасное управление ресурсами](#безопасное-управление-ресурсами)
12. [Интеграция с командами и логированием](#интеграция-с-командами-и-логированием)
13. [Демонстрационные сценарии](#демонстрационные-сценарии)
14. [Интерактивный режим](#интерактивный-режим)
15. [Тестирование](#тестирование)
16. [Соответствие требованиям](#соответствие-требованиям)
17. [Выводы](#выводы)

---

## Цель и задача

**Цель.** Научиться сохранять и восстанавливать внутреннее состояние сложного объекта, не раскрывая детали его реализации, а также обеспечить контроль целостности сохранённых данных и безопасное управление ресурсами.

**Что реализовано.**

| Компонент | Описание |
|---|---|
| `ShopMemento` | Неизменяемый снимок состояния магазина с приватными полями и геттерами |
| `ShopFacade` | Создатель снимка и объект, восстанавливающий из него состояние |
| DTO | Отдельные структуры данных товаров, складских остатков, заказов и настроек |
| `Serialization` | Преобразование DTO и `ShopMemento` в JSON и обратно |
| `JsonParser` | Разбор JSON без сторонних библиотек |
| `ShopSaver` | Запись снимка, заголовка и контрольной суммы в файл |
| `ShopLoader` | Чтение, проверка и десериализация файла |
| `FileValidator` | Проверка сигнатуры, версии и CRC32 |
| `SaveShopCommand`, `LoadShopCommand` | Команды сохранения и загрузки |
| `SaveShopHandler`, `LoadShopHandler` | Разбор пользовательских команд `save` и `load` |
| `ActivateDiscountCommand` | Активация скидки для последнего активного заказа |
| `main.cpp` | Пять автоматических сценариев и интерактивный режим |

---

## Структура проекта

```text
.
├── .vscode/
│   └── tasks.json
├── Attributes/                                     Price, Weight, Quantity
├── Command/
│   ├── Command.h / .cpp                            абстрактная команда
│   ├── CommandHistory/                             история команд
│   └── Commands/                                   команды магазина, save/load и скидки
├── DeliveryService/                                доставка, стратегии и DeliveryProxy
├── Discounts/                                      интерфейс и стратегии скидок
├── DTO/
│   ├── ProductData.h                               данные товара
│   ├── WarehouseStockData.h                        остаток товара на складе
│   ├── OrderItemData.h                             позиция заказа
│   ├── OrderData.h                                 данные заказа
│   ├── ShopSettingsData.h                          настройки магазина
│   └── Serialization/
│       ├── Serialization.h / .cpp                  сериализаторы и десериализаторы
│       └── JsonParser.h / .cpp                     собственный JSON-парсер
├── FileValidator/                                  проверка заголовка и CRC32
├── Handler/
│   ├── Handler.h / .cpp                            базовый обработчик
│   └── Handlers/                                   обработчики пользовательского ввода
├── Logging/                                        логгеры, форматтеры и LoggingProxy
├── ObserverPattern/                                Observable и Observer
├── Order/                                          заказ и оператор вывода
├── OrderManager/                                   управление заказами и статистика
├── Product/                                        товар и оператор вывода
├── ProductFactory/                                 создание товаров
├── ShopFacade/                                     фасад и создатель снимка
├── ShopLoader/                                     загрузка сохранения
├── ShopMemento/                                    снимок состояния
├── ShopSaver/                                      сохранение снимка
├── ShopMediator/                                   координация подсистем
├── Warehouse/                                      склад и остатки
└── main.cpp                                        инициализация, сценарии, ввод
```

Подсистема сохранения отделена от предметных классов. DTO содержат только данные и не зависят от бизнес-логики, а `ShopFacade` остаётся единой точкой входа для пользовательских операций.

---

## Сборка и запуск

Проект использует C++17 и компилятор g++ из MSYS2 UCRT64. Сторонние библиотеки не требуются.

### Сборка в VS Code

В `.vscode/tasks.json` настроена задача **Build magazik.exe**. Она включает все исходные файлы и каталоги заголовков, включая DTO, JSON-сериализацию, сохранение, загрузку и валидацию.

1. Открыть корневую папку проекта в VS Code.
2. Нажать **Ctrl + Shift + B**.
3. Дождаться создания `magazik.exe` в корне проекта.

Путь к компилятору: `C:\msys64\ucrt64\bin\g++.exe`. При другой установке MSYS2 нужно изменить поле `command` в `tasks.json`.

### Ручная сборка

Полная проверочная сборка также выполнялась из корня проекта в среде MSYS2:

```bash
export PATH=/ucrt64/bin:$PATH
includes=""
for dir in . */ */*/; do
    includes="$includes -I$dir"
done
g++ -std=c++17 $includes main.cpp */*.cpp */*/*.cpp -o magazik.exe
```

Запуск в среде MSYS2:

```bash
./magazik.exe
```

В Windows также можно запустить проект двойным щелчком по `run.bat` или командой:

```bat
run.bat
```

Файл `run.bat` включает кодировку UTF-8 через `chcp 65001`, запускает `magazik.exe` и оставляет консоль открытой после завершения программы.

После запуска последовательно выполняются пять демонстрационных сценариев. Они создают файлы `shop1.sav`, `mid.sav` и `promo.sav`. Затем программа переходит в интерактивный режим после нажатия Enter.

---

## Архитектура и UML

### Диаграмма подсистемы сохранения

```mermaid
classDiagram
    class ShopFacade {
        -shared_ptr~Warehouse~ warehouse_
        -shared_ptr~ShopMediator~ mediator_
        -shared_ptr~LoggingProxy~ logger_
        -unordered_map warehouses_
        +createMemento() ShopMemento
        +restore(memento)
        +saveShop(filename)
        +loadShop(filename)
        +activateDiscount(type, value)
    }

    class ShopMemento {
        -vector~ProductData~ productsData_
        -vector~WarehouseStockData~ warehouseStock_
        -vector~OrderData~ ordersData_
        -ShopSettingsData shopSettings_
        -int version_
        -int checksum_
        +getProductData()
        +getWarehouseStock()
        +getOrdersData()
        +getShopSettings()
        +getVersion()
        +getChecksum()
    }

    class ProductData {
        +int id
        +string category
        +string name
        +int price
        +double weight
        +int quantity
    }

    class WarehouseStockData {
        +int warehouseId
        +int productId
        +int quantity
    }

    class OrderItemData {
        +int productId
        +int quantity
        +int priceAtOrder
    }

    class OrderData {
        +int id
        +string customer
        +vector~OrderItemData~ items
        +string status
        +string deliveryType
        +vector~string~ appliedDiscounts
        +string createdAt
    }

    class ShopSettingsData {
        +int maxActiveOrders
        +int warehouseLoadLimit
        +string defaultDeliveryType
        +string region
    }

    class ShopSaver {
        +save(facade, filename)
    }

    class ShopLoader {
        +load(filename) ShopMemento
    }

    class FileValidator {
        +calculateChecksum(data) uint32
        +validateSignature(file) bool
        +validateVersion(file) bool
        +validateChecksum(file) bool
        +validate(filename) bool
    }

    class Command {
        <<abstract>>
        #weak_ptr~ShopFacade~ facade_
        +execute()*
    }

    class SaveShopCommand {
        -string filename_
        +execute()
    }

    class LoadShopCommand {
        -string filename_
        +execute()
    }

    class Handler {
        <<abstract>>
        #shared_ptr~Handler~ next_
        +handle(input) bool*
        +setNext(next)
    }

    class SaveShopHandler {
        +handle(input) bool
    }

    class LoadShopHandler {
        +handle(input) bool
    }

    class LoggingProxy {
        +log(event)
    }

    Command <|-- SaveShopCommand
    Command <|-- LoadShopCommand
    Handler <|-- SaveShopHandler
    Handler <|-- LoadShopHandler
    Handler o-- Handler : next_
    SaveShopHandler ..> SaveShopCommand : создаёт
    LoadShopHandler ..> LoadShopCommand : создаёт
    SaveShopCommand ..> ShopFacade : saveShop()
    LoadShopCommand ..> ShopFacade : loadShop()
    ShopFacade ..> ShopMemento : создаёт и восстанавливает
    ShopFacade ..> ShopSaver : использует
    ShopFacade ..> ShopLoader : использует
    ShopFacade o-- LoggingProxy : logger_
    ShopSaver ..> FileValidator : CRC32
    ShopLoader ..> FileValidator : validate()
    ShopMemento *-- ProductData
    ShopMemento *-- WarehouseStockData
    ShopMemento *-- OrderData
    ShopMemento *-- ShopSettingsData
    OrderData *-- OrderItemData
```

### Последовательность сохранения

```mermaid
sequenceDiagram
    participant U as Пользователь
    participant H as SaveShopHandler
    participant C as SaveShopCommand
    participant F as ShopFacade
    participant S as ShopSaver
    participant V as FileValidator

    U->>H: save filename
    H->>C: создать команду
    C->>F: saveShop(filename)
    F->>F: createMemento()
    F->>S: save(*this, filename)
    S->>S: ShopMementoSerializator()
    S->>V: calculateChecksum(json)
    V-->>S: CRC32
    S->>S: записать заголовок и JSON
    F->>F: лог INFO SAVE
```

### Последовательность загрузки

```mermaid
sequenceDiagram
    participant U as Пользователь
    participant H as LoadShopHandler
    participant C as LoadShopCommand
    participant F as ShopFacade
    participant L as ShopLoader
    participant V as FileValidator

    U->>H: load filename
    H->>C: создать команду
    C->>F: loadShop(filename)
    F->>L: load(filename)
    L->>V: validate(filename)
    alt файл корректен
        V-->>L: true
        L->>L: десериализовать ShopMemento
        L-->>F: снимок
        F->>F: restore(memento)
        F->>F: лог INFO LOAD
    else файл повреждён
        V-->>L: false
        L-->>F: logic_error
        Note over F: текущее состояние не изменяется
    end
```

---

## Паттерн «Снимок»

В работе используются три основные роли паттерна:

| Роль | Реализация |
|---|---|
| Originator — создатель | `ShopFacade` |
| Memento — снимок | `ShopMemento` |
| Хранение и перенос снимка | `ShopSaver`, `ShopLoader` и команды сохранения |

`ShopFacade::createMemento()` собирает данные из складов, заказов и настроек. Для этого предметные объекты предоставляют операции чтения, но наружу не передаётся изменяемое внутреннее состояние фасада.

`ShopMemento` хранит поля в приватной секции и предоставляет только геттеры. Новый снимок создаётся через конструктор. Отсутствие сеттеров предотвращает случайное изменение уже созданного сохранения.

`ShopFacade::restore()` выполняет обратную операцию: проверяет DTO, создаёт новые товары, склады, заказы, доставку и скидки, после чего заменяет текущие подсистемы восстановленными.

Таким образом, сохранение не требует делать поля `ShopFacade`, `Order` или `Warehouse` общедоступными.

---

## Модель сохраняемых данных

### ProductData

Содержит идентификатор, категорию, название, цену, вес и количество товара. Цена, вес и количество представлены простыми типами, поскольку DTO хранит уже извлечённые значения атрибутов `Price`, `Weight` и `Quantity`.

### WarehouseStockData

Связывает товар со складом и фиксирует остаток. При восстановлении проверяется, что каждый товар назначен только одному складу и его количество совпадает с `ProductData`.

### OrderItemData и OrderData

`OrderItemData` хранит идентификатор товара, количество и цену на момент формирования снимка. `OrderData` дополнительно содержит клиента, статус, тип доставки, список применённых скидок и время создания заказа.

Скидки принадлежат конкретным заказам. Отдельный глобальный список `DiscountData` не используется.

### ShopSettingsData

Содержит ограничения магазина, способ доставки по умолчанию и регион. В текущей реализации используются большие условные лимиты, доставка `none` и регион `Russia`.

---

## Формат файла сохранения

Файл имеет текстовый формат и произвольное имя. В сценариях используется расширение `.sav` как сокращение от save.

```text
SHOP_SAVE_V1
1
<8 шестнадцатеричных символов CRC32>
<JSON-тело>
```

Назначение частей:

1. `SHOP_SAVE_V1` — сигнатура, отличающая сохранение магазина от другого файла.
2. `1` — версия формата.
3. CRC32 — контрольная сумма байтов JSON-тела.
4. JSON — сериализованный `ShopMemento`.

Контрольная сумма вычисляется только от JSON, без сигнатуры, версии и строки самой CRC32. Это позволяет обнаружить изменение любого байта сохранённых данных.

---

## Сериализация и десериализация

Сторонняя библиотека JSON не подключалась. Сериализация реализована вручную в `DTO/Serialization/Serialization.cpp`.

Для каждого типа существует пара функций:

- `ProductDataSerializator()` / `ProductDataDeserializator()`;
- `WarehouseStockDataSerializator()` / `WarehouseStockDataDeserializator()`;
- `OrderItemDataSerializator()` / `OrderItemDataDeserializator()`;
- `OrderDataSerializator()` / `OrderDataDeserializator()`;
- `ShopSettingsDataSerializator()` / `ShopSettingsDataDeserializator()`;
- `ShopMementoSerializator()` / `ShopMementoDeserializator()`.

Сериализаторы записывают поля в JSON и экранируют специальные символы строк. Десериализаторы используют собственный `JsonParser`, который представляет значение как `JsonValue` с типами `Null`, `Boolean`, `Number`, `String`, `Array` и `Object`.

При чтении DTO проверяются обязательные поля, их типы и корректность JSON. Ошибка преобразования приводит к исключению и отмене загрузки.

---

## Проверка файла и CRC32

`FileValidator::validate(filename)` открывает файл в бинарном режиме и последовательно передаёт один поток трем проверкам:

1. `validateSignature(std::istream&)` читает первую строку и сравнивает её с `SHOP_SAVE_V1`.
2. `validateVersion(std::istream&)` строго разбирает версию и принимает только `1`.
3. `validateChecksum(std::istream&)` читает CRC32, получает оставшееся JSON-тело и сравнивает сохранённую и вычисленную суммы.

Метод возвращает `false` при невозможности открыть файл, отсутствии обязательных строк, пустом JSON, ошибке чтения, неверной сигнатуре, версии или контрольной сумме.

CRC32 реализован по стандартному побитовому алгоритму с полиномом `0xEDB88320`. Контрольный вектор `123456789` даёт ожидаемое значение `CBF43926`.

`ShopLoader` вызывает общую проверку до десериализации. При несоответствии выбрасывается `std::logic_error("Invalid save file")`, поэтому повреждённые данные не попадают в `ShopFacade::restore()`.

---

## Сохранение и восстановление

### Сохранение

`ShopFacade::saveShop()` вызывает `ShopSaver::save()`. Сохранитель:

1. получает `ShopMemento` у фасада;
2. сериализует его в JSON;
3. вычисляет CRC32;
4. открывает файл в бинарном режиме;
5. записывает заголовок и JSON;
6. вызывает `flush()` и проверяет состояние потока.

После успешной операции создаётся событие журнала `INFO SAVE`.

### Восстановление

`ShopFacade::loadShop()` получает проверенный снимок через `ShopLoader` и вызывает `restore()`.

Восстановление включает:

- проверку версии снимка;
- создание товаров с исходными идентификаторами и атрибутами;
- создание складов и восстановление остатков;
- проверку ссылок между товарами, складами и заказами;
- восстановление заказов, статусов, позиций и времени создания;
- создание стратегии доставки и `DeliveryProxy`;
- повторное применение сохранённых типов скидок;
- восстановление счётчиков активных заказов, оборота и списка клиентов;
- настройку подписок `OrderManager` на события заказов.

Текущее состояние заменяется только после успешного построения новых подсистем. Если при восстановлении возникает исключение, прежние подсистемы остаются на месте, а статические счётчики идентификаторов откатываются к прежним значениям.

После успешной загрузки создаётся событие `INFO LOAD`.

---

## Безопасное управление ресурсами

| Средство | Применение |
|---|---|
| `std::ifstream`, `std::ofstream` | Автоматическое закрытие файлов через RAII |
| `std::shared_ptr` | Совместное владение товарами, подсистемами и логгером |
| `std::weak_ptr<ShopFacade>` | Хранение обратной ссылки в командах без циклического владения |
| `std::unique_ptr` | Единоличное владение логгерами и форматтерами |
| Контейнеры STL | Автоматическое управление памятью DTO и коллекциями |
| Временные подсистемы в `restore()` | Текущее состояние не разрушается до успешного построения нового |
| Откат счётчиков ID | Исключение не оставляет глобальные счётчики в частично изменённом состоянии |

Файловые потоки не копируются и не закрываются вручную. Исключения при вводе-выводе не приводят к утечке дескрипторов.

---

## Интеграция с командами и логированием

Путь пользовательских операций сохранён в архитектуре предыдущей лабораторной:

```text
текст → Handler → Command → ShopFacade → ShopSaver / ShopLoader
```

`SaveShopHandler` разбирает `save <filename>`, а `LoadShopHandler` — `load <filename>`. Команды хранят имя файла и обращаются только к `saveShop()` и `loadShop()` фасада.

`ActivateDiscountHandler` разбирает `activate discount percent 10`. Скидка применяется к последнему заказу со статусом `Pending` или `Paid`. Она сохраняется в `OrderData` и восстанавливается вместе с этим заказом.

Обработчики добавлены в общую цепочку в `main.cpp`. Команды `save`, `load` и `activate discount percent 10` присутствуют в выводе `help`.

Через `LoggingProxy` добавлены источники:

| Источник | Событие |
|---|---|
| `SAVE` | Успешное сохранение состояния |
| `LOAD` | Успешная загрузка и восстановление состояния |
| `ERROR` | Ошибка валидации, чтения или выполнения команды |

Событие успеха записывается только после завершения соответствующей операции.

---

## Демонстрационные сценарии

Все сценарии выполняются автоматически и используют `ShopFacade::processInput()`, как и интерактивный режим.

### Сценарий 1. Сохранение текущего состояния

```text
add product Smartphone "iPhone 15" 100000 0.2 5
create order "Иван" 1 courier Russia
save shop1.sav
```

Товар добавлен, заказ создан, количество на складе уменьшено с 5 до 4. Создан корректный `shop1.sav`, записаны события `USER`, `WAREHOUSE`, `ORDER`, `DELIVERY` и `SAVE`.

### Сценарий 2. Загрузка сохранённого состояния

```text
load shop1.sav
show products
show orders
```

После загрузки отображаются `iPhone 15` с ценой 100000 и остатком 4, а также заказ Ивана со статусом `Pending` и курьерской доставкой. Операция логируется с источником `LOAD`.

### Сценарий 3. Загрузка повреждённого файла

Перед сценарием `corruptSaveFile()` заменяет первый символ JSON-тела `{` на `[`, не пересчитывая контрольную сумму.

```text
load shop1.sav
```

`FileValidator` обнаруживает несовпадение CRC32. В журнал записывается `ERROR Invalid save file`; восстановление не запускается, а текущее состояние остаётся прежним.

### Сценарий 4. Сохранение во время активной работы

```text
save mid.sav
change price 1 90000
load mid.sav
```

Цена товара сначала меняется на 90000, затем загрузка `mid.sav` восстанавливает сохранённое значение 100000. Перезапуск приложения не требуется.

### Сценарий 5. Сохранение и восстановление активных скидок

```text
activate discount percent 10
save promo.sav
load promo.sav
show statistics
```

Скидка применяется к последнему активному заказу, сохраняется в `OrderData` и создаётся заново при загрузке. Статистика показывает один активный заказ, нулевой оборот для неоплаченного заказа, одного клиента и один заказ всего.

---

## Интерактивный режим

После демонстрационных сценариев доступны команды:

```text
add product <type> "<name>" <price> <weight> <quantity>
change price <id> <newPrice>
change quantity <id> <amount>
remove product <id>
move product <id> to <warehouseId>
show products
create order "<customer>" <productIds> <deliveryType> <region>
cancel order <id>
confirm payment <id>
ship order <id>
show orders
show statistics
set_logger console
set_logger file <fileName>
set_logger null
set_format <text|json|csv>
save <filename>
load <filename>
activate discount percent 10
help
exit
```

Имя файла сохранения не должно содержать пробелы. Расширение не проверяется: можно использовать `.sav` или другое имя.

Пример:

```text
add product Laptop "ThinkPad" 150000 1.5 3
create order "Анна" 1 post Russia
save session.sav
change price 1 120000
load session.sav
show products
```

После загрузки будут восстановлены цена 150000 и состояние заказа на момент сохранения.

---

## Тестирование

Проверка включала полную сборку, автоматический запуск пяти сценариев и отдельные временные тестовые программы. После проверок временные исполняемые файлы, исходники тестов и сохранения были удалены.

| Область | Проверка | Результат |
|---|---|---|
| CRC32 | Контрольная строка `123456789` даёт `CBF43926` | пройдено |
| `ProductData` | Все поля сохраняются после цикла JSON → DTO | пройдено |
| `WarehouseStockData` | Восстанавливаются склад, товар и количество | пройдено |
| `OrderItemData` | Восстанавливаются товар, количество и цена | пройдено |
| `OrderData` | Восстанавливаются вложенные позиции, статус, доставка, скидки и дата | пройдено |
| `ShopSettingsData` | Восстанавливаются все настройки | пройдено |
| `ShopMemento` | Сохраняются все коллекции, версия и контрольная сумма | пройдено |
| Экранирование | Русский текст, кавычки, обратный слэш и перевод строки не повреждаются | пройдено |
| Категории | `Smartphone`, `Laptop` и `Tablet` проходят полный цикл | пройдено |
| Товары | После загрузки восстанавливаются исходные цены и остатки | пройдено |
| Склады | Сохраняется распределение товара по двум складам | пройдено |
| Заказ | Восстанавливаются клиент, две позиции, доставка и время создания | пройдено |
| Скидка | Тип `percent` восстанавливается внутри заказа | пройдено |
| Отмена изменений | Товар, добавленный после сохранения, отсутствует после загрузки | пройдено |
| Неверная CRC32 | Изменённый JSON отклоняется с `Invalid save file` | пройдено |
| Откат состояния | Снимки до и после отклонённой загрузки полностью совпадают | пройдено |
| Команды | Цикл `add product → save → remove → load` восстанавливает товар | пройдено |
| Логирование | После успешных операций появляются источники `SAVE` и `LOAD` | пройдено |
| Сценарии | Все пять сценариев выполняются последовательно | пройдено |
| Сборка | Все исходники компилируются как единая программа | пройдено |

### Семантика присваивания и копирования

DTO содержат строки и контейнеры STL, поэтому их копирование создаёт независимые значения. Отдельно проверено глубокое копирование `std::vector<OrderData>`: изменение вложенного `OrderItemData` в копии не меняет исходный объект.

Это отличается от копирования `std::shared_ptr`: такой указатель копирует ссылку на общий объект, а не сам объект. Поэтому снимок использует собственные DTO и контейнеры значений, а не просто копирует указатели на изменяемые заказы и товары.

Объекты `Order`, `OrderManager` и файловый логгер не поддерживают небезопасное копирование; владение ими организовано через умные указатели или запрещено явно.

---

## Соответствие требованиям

| Требование | Где реализовано |
|---|---|
| Паттерн «Снимок» | `ShopMemento`, `ShopFacade::createMemento()`, `restore()` |
| Приватные данные снимка | Поля и геттеры `ShopMemento` |
| DTO для предметных данных | Каталог `DTO/` |
| Сериализация всех категорий | `DTO/Serialization/Serialization.*` |
| Десериализация и разбор JSON | `Serialization.*`, `JsonParser.*` |
| Запись состояния | `ShopSaver` |
| Чтение состояния | `ShopLoader` |
| Проверка сигнатуры | `FileValidator::validateSignature(std::istream&)` |
| Проверка версии | `FileValidator::validateVersion(std::istream&)` |
| Проверка контрольной суммы | `FileValidator::validateChecksum(std::istream&)` |
| Детерминированная CRC32 | `FileValidator::calculateChecksum()` |
| Общая проверка файла | `FileValidator::validate(filename)` |
| Валидация перед десериализацией | `ShopLoader::load()` |
| Методы фасада | `ShopFacade::saveShop()`, `loadShop()` |
| Команды сохранения | `SaveShopCommand`, `LoadShopCommand` |
| Обработчики ввода | `SaveShopHandler`, `LoadShopHandler` |
| Цепочка обязанностей | Подключение обработчиков в `main.cpp` |
| Логирование `SAVE` и `LOAD` | `ShopFacade::saveShop()`, `loadShop()` |
| Пять сценариев | `main.cpp` |
| Отмена загрузки при неверной CRC32 | `FileValidator`, `ShopLoader` |
| Безопасные ресурсы | RAII, умные указатели, временные подсистемы при restore |
| UML и отчёт | Разделы выше в `README.md` |

---

## Выводы

- В приложение добавлен полный цикл сохранения и восстановления состояния магазина.
- `ShopFacade` выступает создателем снимка, поэтому внутренние поля предметных классов не становятся общедоступными.
- DTO отделяют сохраняемое представление от бизнес-объектов и обеспечивают независимое копирование данных.
- Собственные сериализатор и JSON-парсер позволяют обойтись без внешних зависимостей.
- Сигнатура, версия и CRC32 защищают от загрузки чужого, неподдерживаемого или изменённого файла.
- Ошибка валидации отменяет загрузку до изменения текущего состояния.
- Восстановление строит новые подсистемы заранее и заменяет старые только после успешной проверки данных.
- Файловые потоки и динамические объекты управляются через RAII и умные указатели.
- Новые операции встроены в существующие «Команду», «Цепочку обязанностей», «Фасад» и логирование.
- Пять сценариев и отдельные тесты подтвердили сериализацию, восстановление, сохранение скидок и откат при неверной контрольной сумме.

**Известные ограничения и осознанные решения:**

- Поддерживается только версия формата `1` и скидка `percent 10`.
- Активная скидка привязана к последнему активному заказу, а не к глобальному списку промоакций.
- Пустые склады без товаров не представлены отдельной записью в формате.
- Регион восстановленного заказа берётся из общих настроек сохранения.
- `priceAtOrder` содержит цену товара на момент создания снимка.
- Ресурсы службы доставки и баланс платёжной системы задаются заново при восстановлении.
- Поля производителя, базовых характеристик, срока действия скидки и НДС в текущий формат не входят.
- Формат рассчитан на однопоточное использование и локальные файлы без синхронизации одновременной записи.
