#pragma once

#include <string>
#include <vector>
#include <cstdint>

class Rom {
public:
    Rom(const std::string file_path);

    const std::vector<uint8_t>& get_data() const;

private:
    std::vector<uint8_t> data;
};
