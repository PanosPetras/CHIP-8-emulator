#include "FrameBuffer.h"

void FrameBuffer::clear() {
    for(auto& row: pixels) {
        row.fill(false);
    }
}

void FrameBuffer::set_pixel(
    uint8_t x, 
    uint8_t y, 
    bool value
) {
    if(x < WIDTH && y < HEIGHT) {
        pixels[y][x] = value;
    }
}

bool FrameBuffer::get_pixel(
    uint8_t x, 
    uint8_t y
) const {
    if(x < WIDTH && y < HEIGHT) {
        return pixels[y][x];
    }
    return false;
}

bool FrameBuffer::xor_pixel(
    uint8_t x,
    uint8_t y,
    bool value
) {
    if(x < WIDTH && y < HEIGHT) {
        bool was_on = pixels[y][x];
        pixels[y][x] ^= value;
        bool is_on = pixels[y][x];
        return was_on && !is_on;
    }
    return false;
}

const std::array<std::array<bool, FrameBuffer::WIDTH>, FrameBuffer::HEIGHT>& FrameBuffer::get_pixels() const {
    return pixels;
}
