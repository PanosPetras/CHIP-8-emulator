#include "Memory.h"

uint8_t Memory::read(
    uint16_t address
) const {
    return data[address];
}

std::span<const uint8_t> Memory::read(
    uint16_t address, 
    uint16_t length
) const {
    return std::span<const uint8_t>(
        data.begin() + address, 
        data.begin() + address + length
    );
}

void Memory::write(
    uint16_t address, 
    uint8_t value
) {
    data[address] = value;
}

void Memory::write(
    uint16_t address, 
    std::span<const uint8_t> values
) {
    for(size_t i = 0; i < values.size(); ++i) {
        data[address + i] = values[i];
    }
}

void Memory::clear() {
    data.fill(0);
}

uint8_t& Memory::operator[](
    uint16_t address
) {
    return data[address];
}

const uint8_t& Memory::operator[](
    uint16_t address
) const {
    return data[address];
}
