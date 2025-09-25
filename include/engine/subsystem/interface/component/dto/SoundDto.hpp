#pragma once

#include <string>

#include "bboc/engine/subsystem/interface/MusicStatus.hpp"

namespace BBOC {
    struct SoundDto {
        std::string resource;
        double volume;
        bool loop;

        MusicStatus status;
    };
}
