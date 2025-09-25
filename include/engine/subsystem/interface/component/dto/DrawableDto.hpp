#pragma once

#include <string>

#include "bboc/engine/math/dto/Rectangle2iDto.hpp"
#include "bboc/engine/math/dto/Vector2dDto.hpp"

namespace BBOC {
    struct DrawableDto
    {
        std::string resource;
        Rectangle2iDto textureRect;
        double offsetX = 0;
        double offsetY = 0;
        double rotation = 0;
        Vector2dDto origin;
        bool loop = false;
        bool centered = false;
    };
}
