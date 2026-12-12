#include"FileValidator.h"

#include<string>
#include<cstdint>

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