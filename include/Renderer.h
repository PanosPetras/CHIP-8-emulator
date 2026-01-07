#pragma once

#include "FrameBuffer.h"

class SDL_Window;
class SDL_Renderer;
class SDL_Texture;
class RendererConfiguration;

class Renderer {
public:
    static constexpr uint16_t FRAMES_PER_SECOND = 60;

    Renderer(
        FrameBuffer& frame_buffer,
        const RendererConfiguration& configuration
    );
    ~Renderer();

    void clear_screen();
    void draw();

private:
    const uint32_t BACKGROUND_COLOR;
    const uint32_t FOREGROUND_COLOR;
    
    SDL_Window* window;
    SDL_Renderer* sdl_renderer;
    SDL_Texture* texture;

    FrameBuffer& frame_buffer;
};
