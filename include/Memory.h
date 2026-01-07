#pragma once

#include <cstdint>
#include <array>
#include <span>

class Memory {
public:
    static constexpr uint16_t KB = 1024;
    static constexpr uint16_t SIZE = 4 * KB;

    uint8_t read(uint16_t address) const;
    std::span<const uint8_t> read(uint16_t address, uint16_t length) const;
    void write(uint16_t address, uint8_t value);
    void write(uint16_t address, std::span<const uint8_t> data);

    void clear();

    uint8_t& operator[](uint16_t address);
    const uint8_t& operator[](uint16_t address) const;

private:
    std::array<uint8_t, SIZE> data;
};
