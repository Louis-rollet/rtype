#pragma once

#include "bboc/engine/event/EventBus.hpp"

#include <string>

namespace BBOC {
    class ISubsystem {
    public:
        virtual ~ISubsystem() = default;

        [[nodiscard]] virtual const std::string & getName() const = 0;

        [[nodiscard]] virtual EventBus & getEventBus() = 0;
        [[nodiscard]] virtual const EventBus & getEventBus() const = 0;

        virtual void cycle() = 0;
        virtual void trip() = 0;
        virtual void tick() = 0;
    };
};
