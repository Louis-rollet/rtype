#pragma once

#include "bboc/engine/util/UID.hpp"

namespace BBOC
{
    struct ServerRemoveActorDto
    {
        UID id;
        UID worldId;
    };
} // BBOC
