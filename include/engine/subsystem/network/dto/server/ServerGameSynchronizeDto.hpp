#pragma once

#include "bboc/engine/util/UID.hpp"

#include <rfl/Bytestring.hpp>

namespace BBOC {
    struct ServerGameSynchronizeDto {
        UID worldId;
        UID worldType;

        rfl::Bytestring gameData;
        rfl::Bytestring worldData;
    };
}
