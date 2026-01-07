#include <SDL2/SDL.h>
#include "Renderer.h"
#include "RendererConfiguration.h"

Renderer::Renderer(
    FrameBuffer& frame_buffer,
    const RendererConfiguration& configuration
): BACKGROUND_COLOR(configuration.background_color),
   FOREGROUND_COLOR(configuration.foreground_color),
   frame_buffer(frame_buffer) {
    window = SDL_CreateWindow(
        "CHIP-8 Emulator",
        SDL_WINDOWPOS_UNDEFINED,
        SDL_WINDOWPOS_UNDEFINED,
        FrameBuffer::WIDTH * 10,
        FrameBuffer::HEIGHT * 10,
        SDL_WINDOW_SHOWN
    );

    sdl_renderer = SDL_CreateRenderer(
        window, 
        -1, 
        SDL_RENDERER_ACCELERATED
    );

    texture = SDL_CreateTexture(
        sdl_renderer,
        SDL_PIXELFORMAT_RGBA8888,
        SDL_TEXTUREACCESS_STREAMING,
        64, 
        32
    );
}

Renderer::~Renderer() {
    SDL_DestroyTexture(texture);
    SDL_DestroyRenderer(sdl_renderer);
    SDL_DestroyWindow(window);
}

void Renderer::clear_screen() {
    SDL_SetRenderDrawColor(sdl_renderer, 0, 0, 0, 255);
    SDL_RenderClear(sdl_renderer);
    SDL_RenderPresent(sdl_renderer);
}

void Renderer::draw() {
    const auto& pixels = frame_buffer.get_pixels();
    uint32_t pixel_data[FrameBuffer::WIDTH * FrameBuffer::HEIGHT];

    for(size_t y = 0; y < FrameBuffer::HEIGHT; ++y) {
        for(size_t x = 0; x < FrameBuffer::WIDTH; ++x) {
            size_t index = y * FrameBuffer::WIDTH + x;
            if(pixels[y][x]) {
                pixel_data[index] = FOREGROUND_COLOR;
            } else {
                pixel_data[index] = BACKGROUND_COLOR;
            }
        }
    }

    SDL_UpdateTexture(
        texture, 
        nullptr, 
        pixel_data, 
        FrameBuffer::WIDTH * sizeof(uint32_t)
    );

    SDL_RenderClear(sdl_renderer);
    SDL_RenderCopy(sdl_renderer, texture, nullptr, nullptr);
    SDL_RenderPresent(sdl_renderer);
}
