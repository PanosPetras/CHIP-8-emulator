#pragma once

#include <cstdint>
#include <string>
#include <optional>

struct RendererConfiguration {
public:
    const uint32_t background_color;
    const uint32_t foreground_color;

    static std::optional<RendererConfiguration> from_file(const std::string& filepath);
    static RendererConfiguration default_configuration();
    static RendererConfiguration from_file_or_default(const std::string& filepath);

private:
    RendererConfiguration(uint32_t background_color, uint32_t foreground_color);
};
