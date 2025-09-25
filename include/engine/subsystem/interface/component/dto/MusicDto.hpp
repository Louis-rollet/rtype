#pragma once

#include <string>

#include "bboc/engine/subsystem/interface/MusicStatus.hpp"

namespace BBOC {
    struct MusicDto {
        std::string resource;
        double volume;
        bool loop;

        MusicStatus status;
    };
}
