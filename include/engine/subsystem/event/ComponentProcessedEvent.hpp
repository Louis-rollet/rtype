#pragma once

#include "bboc/engine/event/Event.hpp"

#include "bboc/engine/actor/Actor.hpp"
#include "bboc/engine/component/Component.hpp"

#include <typeinfo>

namespace BBOC {
    struct ComponentProcessedEvent : public Event {
        ComponentProcessedEvent(const std::type_info &type, const std::weak_ptr<Actor> &actor,
                                const std::weak_ptr<Component> &component) :
            type(type), actor(actor), component(component) {}

        const std::type_info &type;
        const std::weak_ptr<Actor> actor;
        const std::weak_ptr<Component> component;
    };
};
