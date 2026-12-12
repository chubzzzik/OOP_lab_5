#include"FileValidator.h"

#include<string>
#include<cstdint>
#include<cctype>
#include<stdexcept>

std::uint32_t FileValidator::calculateChecksum(const std::string& data){
    std::uint32_t crc = 0xFFFFFFFFu;

    for(unsigned char byte : data){
        crc ^= byte;

        for(int bit = 0; bit < 8; bit++){
            if((crc & 1u) != 0){
                crc = (crc >> 1) ^ 0xEDB88320u;
            }
            else{
                crc >>= 1;
            }
        }
    }

    return crc ^ 0xFFFFFFFFu;
}

bool FileValidator::validateSignature(const std::string& signature){
    return signature == "SHOP_SAVE_V1";
}

bool FileValidator::validateVersion(const std::string& version){
    try{
        std::size_t parsedCharacters = 0;
        const int value = std::stoi(version, &parsedCharacters);
        return parsedCharacters == version.size() && value == 1;
    }
    catch(const std::exception&){
        return false;
    }
}

bool FileValidator::validateChecksum(const std::string& checksum, const std::string& jsonBody){
    if(checksum.size() != 8){
        return false;
    }

    for(unsigned char character : checksum){
        if(std::isxdigit(character) == 0){
            return false;
        }
    }

    try{
        std::size_t parsedCharacters = 0;
        const unsigned long storedChecksum = std::stoul(checksum, &parsedCharacters, 16);
        if(parsedCharacters != checksum.size()){
            return false;
        }
        return static_cast<std::uint32_t>(storedChecksum) == calculateChecksum(jsonBody);
    }
    catch(const std::exception&){
        return false;
    }
}
