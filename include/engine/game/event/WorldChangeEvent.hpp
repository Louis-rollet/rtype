#pragma once

#include "bboc/engine/event/Event.hpp"
#include "bboc/engine/util/UID.hpp"

namespace BBOC
{
    class WorldChangeEvent : public Event
    {
    public:
        explicit WorldChangeEvent(UID worldId) : worldId(worldId) {}

        UID worldId;
    };
}
