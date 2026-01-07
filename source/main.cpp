#include <chrono>
#include <thread>
#include <iostream>
#include <string>
#include "Processor.h"
#include "Renderer.h"
#include "Rom.h"
#include "Font.h"
#include "Input.h"
#include "Audio.h"
#include "RendererConfiguration.h"
#include "SDL.h"

int main(
    int argc,
    char *argv[]
) {
    if(argc < 2 || argc > 3) {
        std::cerr << "Usage: " << argv[0] << " <ROM file> [config file]" << std::endl;
        return 1;
    }

    RendererConfiguration config = (argc == 3) ?
        RendererConfiguration::from_file_or_default(argv[2]) :
        RendererConfiguration::default_configuration();

    SDL sdl;

    Memory ram;
    Input input;
    FrameBuffer frame_buffer;
    Audio audio;
    Processor cpu(ram, input, frame_buffer);
    Renderer gpu(frame_buffer, config);

    ram.clear();
    ram.write(Font::LOAD_ADDRESS, Font::data);
    {
        Rom rom(argv[1]);
        ram.write(Processor::START_ADDRESS, rom.get_data());
    }

    using namespace std::chrono;

    const auto cpu_period = microseconds(1'000'000 / Processor::CYCLES_PER_SECOND);
    const auto timer_period = microseconds(1'000'000 / Processor::TIMER_TICKS_PER_SECOND);
    const auto frame_period = microseconds(1'000'000 / Renderer::FRAMES_PER_SECOND);

    auto last_cpu_time = steady_clock::now();
    auto last_timer_time = last_cpu_time;
    auto last_frame_time = last_cpu_time;

    while(!input.should_quit()) {
        auto now = steady_clock::now();

        if(now - last_cpu_time >= cpu_period) {
            input.update();
            auto instruction = cpu.fetch();
            cpu.execute(instruction);
            last_cpu_time = now;
        }

        if(now - last_timer_time >= timer_period) {
            cpu.timer_tick();

            if(cpu.should_beep()) {
                audio.start_beep();
            } else {
                audio.stop_beep();
            }

            last_timer_time = now;
        }

        if(now - last_frame_time >= frame_period) {
            gpu.draw();
            last_frame_time = now;
        }

        auto next_cpu = last_cpu_time + cpu_period;
        auto next_timer = last_timer_time + timer_period;
        auto next_frame = last_frame_time + frame_period;

        auto next_event = std::min({next_cpu, next_timer, next_frame});
        std::this_thread::sleep_until(next_event);
    }

    return 0;
}
