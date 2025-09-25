#pragma once


#include "bboc/engine/event/Event.hpp"

#include "bboc/engine/actor/Actor.hpp"

namespace BBOC
{
    struct ActorAddedEvent : public Event
    {
        explicit ActorAddedEvent(std::shared_ptr<Actor> actor, UID worldId) : actor(actor), worldId(worldId)
        {}

        std::shared_ptr<Actor> actor;
        UID worldId;
    };
} // BBOC
