#pragma once

#include "bboc/engine/subsystem/network/dto/server/ServerUpdateComponentDto.hpp"

#include "bboc/engine/util/UID.hpp"
#include "rfl/Bytestring.hpp"

#include <vector>
#include <optional>

namespace BBOC
{
    struct ServerUpdateActorDto
    {
        UID id;
        UID worldId;
        UID actorType;
        double positionX;
        double positionY;
        double scaleX;
        double scaleY;
        double rotation;

        bool followCamera;

        std::vector<ServerUpdateComponentDto> componentsData;
        std::optional<rfl::Bytestring> actorData;
    };
} // BBOC
