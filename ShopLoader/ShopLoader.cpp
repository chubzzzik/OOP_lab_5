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
    if(!FileValidator::validate(filename)){
        throw std::logic_error("Invalid save file");
    }

    std::ifstream file(filename, std::ios::binary);
    if(!file.is_open()){
        throw std::runtime_error("Cannot open the file");
    }

    std::string signature;
    std::string version;
    std::string checksum;
    std::getline(file, signature);
    std::getline(file, version);
    std::getline(file, checksum);

    std::ostringstream jsonStream;
    jsonStream << file.rdbuf();
    const std::string jsonBody = jsonStream.str();

    const int digitVersion = std::stoi(version);
    const std::uint32_t digitChecksum = std::stoul(checksum, nullptr, 16);
    return ShopMementoDeserializator(jsonBody, digitVersion, digitChecksum);
}