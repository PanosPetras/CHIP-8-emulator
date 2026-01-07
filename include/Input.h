#pragma once

#include <array>
#include <optional>

class Input {
public:
    enum Key {
        KEY_1 = 0x1,
        KEY_2 = 0x2,
        KEY_3 = 0x3,
        KEY_C = 0xC,
        KEY_4 = 0x4,
        KEY_5 = 0x5,
        KEY_6 = 0x6,
        KEY_D = 0xD,
        KEY_7 = 0x7,
        KEY_8 = 0x8,
        KEY_9 = 0x9,
        KEY_E = 0xE,
        KEY_A = 0xA,
        KEY_0 = 0x0,
        KEY_B = 0xB,
        KEY_F = 0xF
    };

    void update();
    bool is_key_pressed(Key key);
    bool is_key_pressed(uint8_t key);
    std::optional<Key> is_any_key_pressed();
    bool should_quit();

private:
    std::array<bool, 16> _key_states = { false };
    bool _should_quit = false;
};
