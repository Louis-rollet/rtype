#pragma once

#include <string>
#include <array>
#include <cstdint>

namespace BBOC {
    struct TextDto {
        std::string text;
        std::string font;
        unsigned int characterSize;
        double offsetX;
        double offsetY;
        std::array<std::uint8_t, 4> color;
        bool centered;
    };
}
