#include "Audio.h"
#include <cmath>
#include <iostream>

static uint32_t sample_index = 0;

void Audio::audio_callback(void* userdata, uint8_t* stream, int len) {
    Audio* audio = static_cast<Audio*>(userdata);

    if(!audio->is_playing) {
        SDL_memset(stream, 0, len);
        return;
    }

    const float frequency = 440.0f;
    const float amplitude = 0.1f;
    const int sample_rate = 44100;

    int16_t* buffer = reinterpret_cast<int16_t*>(stream);
    int samples = len / sizeof(int16_t);

    for(int i = 0; i < samples; ++i) {
        float time = static_cast<float>(sample_index++) / sample_rate;
        float value = amplitude * std::sin(2.0f * M_PI * frequency * time);
        buffer[i] = static_cast<int16_t>(value * 32767.0f);
    }
}

Audio::Audio() {
    SDL_AudioSpec desired_spec, obtained_spec;

    desired_spec.freq = 44100;
    desired_spec.format = AUDIO_S16SYS;
    desired_spec.channels = 1;
    desired_spec.samples = 2048;
    desired_spec.callback = audio_callback;
    desired_spec.userdata = this;

    device_id = SDL_OpenAudioDevice(nullptr, 0, &desired_spec, &obtained_spec, 0);

    if(device_id == 0) {
        SDL_Log("Failed to open audio device: %s", SDL_GetError());
    }
}

Audio::~Audio() {
    if(device_id != 0) {
        SDL_CloseAudioDevice(device_id);
    }
}

void Audio::start_beep() {
    if(!is_playing && device_id != 0) {
        is_playing = true;
        sample_index = 0;
        SDL_PauseAudioDevice(device_id, 0);
    }
}

void Audio::stop_beep() {
    if(is_playing && device_id != 0) {
        is_playing = false;
        SDL_PauseAudioDevice(device_id, 1);
    }
}
