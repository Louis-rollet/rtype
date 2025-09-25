#pragma once

#include "bboc/engine/actor/Actor.hpp"

#include "bboc/engine/event/Event.hpp"

#include <memory>

namespace BBOC {
    struct ActorProcessedEvent : public Event {
        ActorProcessedEvent(const std::weak_ptr<Actor> &actor) : actor(actor) {}

        const std::weak_ptr<Actor> actor;
    };
}
