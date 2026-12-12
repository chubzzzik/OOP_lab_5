#pragma once

#include<cstdint>
#include<string>
#include<iosfwd>

class FileValidator{
    public:
    static std::uint32_t calculateChecksum(const std::string& data);
    static bool validateSignature(std::istream& file);
    static bool validateVersion(std::istream& file);
    static bool validateChecksum(std::istream& file);
    static bool validate(const std::string& filename);
};

// Формат файла сохранения:
// 1. Первая строка — сигнатура SHOP_SAVE_V1.
// 2. Вторая строка — версия формата: 1.
// 3. Третья строка — CRC32 JSON-тела: 8 шестнадцатеричных символов.
// 4. Остальное содержимое — JSON в UTF-8 с ключами productsData, warehouseStock,
//    ordersData, shopSettings.
// CRC32 вычисляется только по байтам JSON-тела, без сигнатуры, версии
// и самой контрольной суммы.
//
// Пример:
// SHOP_SAVE_V1
// 1
// 1a2b3c4d
// {"productsData":[],"warehouseStock":[],"ordersData":[],"shopSettings":{}}

