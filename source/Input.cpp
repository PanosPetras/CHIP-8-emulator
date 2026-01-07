#include <SDL2/SDL.h>
#include "Input.h"

void Input::update() {
    SDL_Event event;

    while(SDL_PollEvent(&event)) {
        if(event.type == SDL_QUIT) {
            _should_quit = true;
        } else if(event.type == SDL_KEYDOWN || event.type == SDL_KEYUP) {
            bool is_pressed = (event.type == SDL_KEYDOWN);
            switch(event.key.keysym.sym) {
                case SDLK_1: _key_states[KEY_1] = is_pressed; break;
                case SDLK_2: _key_states[KEY_2] = is_pressed; break;
                case SDLK_3: _key_states[KEY_3] = is_pressed; break;
                case SDLK_4: _key_states[KEY_C] = is_pressed; break;
                case SDLK_q: _key_states[KEY_4] = is_pressed; break;
                case SDLK_w: _key_states[KEY_5] = is_pressed; break;
                case SDLK_e: _key_states[KEY_6] = is_pressed; break;
                case SDLK_r: _key_states[KEY_D] = is_pressed; break;
                case SDLK_a: _key_states[KEY_7] = is_pressed; break;
                case SDLK_s: _key_states[KEY_8] = is_pressed; break;
                case SDLK_d: _key_states[KEY_9] = is_pressed; break;
                case SDLK_f: _key_states[KEY_E] = is_pressed; break;
                case SDLK_z: _key_states[KEY_A] = is_pressed; break;
                case SDLK_x: _key_states[KEY_0] = is_pressed; break;
                case SDLK_c: _key_states[KEY_B] = is_pressed; break;
                case SDLK_v: _key_states[KEY_F] = is_pressed; break;
                default: break;
            }
        }
    }
}

bool Input::is_key_pressed(
    Key key
) {
    return _key_states[key];
}

bool Input::is_key_pressed(
    uint8_t key
) {
    return _key_states[key];
}

std::optional<Input::Key> Input::is_any_key_pressed() {
    for(size_t i = 0; i < _key_states.size(); ++i) {
        if(_key_states[i]) {
            return static_cast<Key>(i);
        }
    }
    
    return std::nullopt;
}

bool Input::should_quit() {
    return _should_quit;
}
