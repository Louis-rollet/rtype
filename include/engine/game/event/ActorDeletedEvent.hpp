#pragma once


#include "bboc/engine/event/Event.hpp"

#include "bboc/engine/actor/Actor.hpp"

namespace BBOC
{
    struct ActorDeletedEvent : public Event
    {
        explicit ActorDeletedEvent(UID id, UID worldId) : id(id), worldId(worldId)
        {}

        UID id;
        UID worldId;
    };
} // BBOC
