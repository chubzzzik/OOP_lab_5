#include"ShopSaver.h"
#include"ShopFacade.h"
#include"ShopMemento.h"
#include"Serialization.h"
#include"FileValidator.h"

#include<string>
#include<fstream>
#include<stdexcept>
#include<cstdint>
#include<sstream>
#include<iostream>
#include<iomanip>


void ShopSaver::save(const ShopFacade& facade, const std::string& filename){
    ShopMemento memento = facade.createMemento();
    std::ofstream file(filename, std::ios::binary);
    if (!file.is_open()) {
        throw std::runtime_error("Cannot open the file");
    }

    std::string serialization = ShopMementoSerializator(memento);
    std::uint32_t checksum = FileValidator::calculateChecksum(serialization);

    std::ostringstream oss;
    oss << std::hex << std::uppercase << std::setw(8) << std::setfill('0') << checksum;
    file << "SHOP_SAVE_V1\n" << memento.getVersion() << "\n" << oss.str() << "\n";  
    file << serialization;
    file.flush();
    if(file.fail()){
        throw std::runtime_error("Error while writing");
    }
}