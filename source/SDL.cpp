#include "SDL.h"
#include <SDL2/SDL.h>

SDL::SDL() {
    SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO);
}

SDL::~SDL() {
    SDL_Quit();
}
