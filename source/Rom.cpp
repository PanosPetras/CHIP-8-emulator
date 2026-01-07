#include "Rom.h"
#include <fstream>

Rom::Rom(
    const std::string file_path
) {
    std::ifstream file(file_path, std::ios::binary);

    if(!file) {
        throw std::runtime_error("Failed to open ROM file: " + file_path);
    }

    file.seekg(0, std::ios::end);
    auto size = file.tellg();
    file.seekg(0, std::ios::beg);
    
    data.resize(size);
    file.read(reinterpret_cast<char*>(data.data()), size);

    if(data.empty()) {
        throw std::runtime_error("ROM file is empty: " + file_path);
    }
}

const std::vector<uint8_t> &Rom::get_data() const {
    return data;
}
