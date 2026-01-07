#pragma once

#include <SDL2/SDL.h>
#include <cstdint>

class Audio {
public:
    Audio();
    ~Audio();

    void start_beep();
    void stop_beep();

private:
    SDL_AudioDeviceID device_id;
    bool is_playing = false;

    static void audio_callback(void* userdata, uint8_t* stream, int len);
};
