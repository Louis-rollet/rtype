#pragma once

#include <string>
#include <vector>

#include "bboc/engine/math/dto/Rectangle2dDto.hpp"
#include "bboc/engine/math/dto/Vector2dDto.hpp"

namespace BBOC {
    struct AnimatedDrawableDto {
        std::string resource;
        Rectangle2dDto textureRect;
        double offsetX = 0;
        double offsetY = 0;
        double rotation = 0;
        Vector2dDto origin;
        bool loop = false;
        bool centered = false;

        std::vector<std::vector<Rectangle2dDto>> animations;
        std::vector<bool> isLooped;
        std::vector<int> nextAnimationIndex;

        int currentAnimationIndex = 0;
        int currentFrameIndex = 0;
        double frameDuration = 0;
        double delta = 0;
        bool running = true;
    };
} // BBOC
