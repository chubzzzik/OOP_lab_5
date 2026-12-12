#include"ShopLoader.h"
#include"ShopMemento.h"
#include"FileValidator.h"
#include"Serialization.h"

#include<string>
#include<fstream>
#include<stdexcept>
#include<cstdint>
#include<sstream>
#include<iostream>
#include<iomanip>

ShopMemento ShopLoader::load(const std::string& filename){
    std::ifstream file(filename, std::ios::binary);
    if (!file.is_open()) {
        throw std::runtime_error("Cannot open the file");
    }

    std::string signature, version, checksum;
    if(!std::getline(file, signature)){
        throw std::runtime_error("There is no signature");
    }
    if(!std::getline(file, version)){
        throw std::runtime_error("There is no version");
    }
    if(!std::getline(file, checksum)){
        throw std::runtime_error("There is no checksum");
    }

    std::ostringstream oss;
    oss << file.rdbuf();
    std::string jsonBody = oss.str();

    if(file.bad()){
        throw std::runtime_error("Error on reading file");
    }
    if(jsonBody.empty()){
        throw std::runtime_error("Json body is empty");
    }

    if(!FileValidator::validateSignature(signature)){
        throw std::logic_error("Wrong signature");
    }
    if(!FileValidator::validateVersion(version)){
        throw std::logic_error("Wrong version");
    }
    if(!FileValidator::validateChecksum(checksum, jsonBody)){
        throw std::logic_error("Wrong checksum");
    }

    int digitVersion = std::stoi(version);
    std::uint32_t digitChecksum = std::stoul(checksum, 0, 16);
    return ShopMementoDeserializator(jsonBody, digitVersion, digitChecksum);
}