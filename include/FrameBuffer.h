#pragma once

#include <cstdint>
#include <array>

class FrameBuffer {
public:
    static constexpr uint8_t WIDTH = 64;
    static constexpr uint8_t HEIGHT = 32;

    void clear();
    void set_pixel(uint8_t x, uint8_t y, bool value);
    bool get_pixel(uint8_t x, uint8_t y) const;
    bool xor_pixel(uint8_t x, uint8_t y, bool value);

    const std::array<std::array<bool, WIDTH>, HEIGHT>& get_pixels() const;

private:
    std::array<std::array<bool, WIDTH>, HEIGHT> pixels = {};
};
