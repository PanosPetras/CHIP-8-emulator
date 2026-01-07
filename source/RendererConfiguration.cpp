#include "RendererConfiguration.h"
#include <fstream>
#include <nlohmann/json.hpp>

using json = nlohmann::json;

RendererConfiguration::RendererConfiguration(
    uint32_t background_color,
    uint32_t foreground_color
): background_color(background_color), foreground_color(foreground_color) {}

std::optional<RendererConfiguration> RendererConfiguration::from_file(
    const std::string& filepath
) {
    try {
        std::ifstream file(filepath);
        if (!file.is_open()) {
            return std::nullopt;
        }

        json config = json::parse(file);

        auto parse_color = [](const json& value) -> uint32_t {
            if(value.is_string()) {
                std::string color_str = value.get<std::string>();
                return std::stoul(color_str, nullptr, 16);
            } else if (value.is_number()) {
                return value.get<uint32_t>();
            }
            throw std::runtime_error("Invalid color format");
        };

        uint32_t bg_color = parse_color(config["background_color"]);
        uint32_t fg_color = parse_color(config["foreground_color"]);

        return RendererConfiguration(bg_color, fg_color);
    } catch (...) {
        return std::nullopt;
    }
}

RendererConfiguration RendererConfiguration::default_configuration() {
    return RendererConfiguration(0x000000FF, 0xFFFFFFFF);
}

RendererConfiguration RendererConfiguration::from_file_or_default(const std::string& filepath) {
    auto config = from_file(filepath);
    return config.value_or(default_configuration());
}
