#pragma once

#include "bboc/engine/event/Event.hpp"

#include <string>

namespace BBOC {
    struct InterfaceActionReleaseEvent : public Event {
        InterfaceActionReleaseEvent(std::string action, Connection connection) :
            action(action), connection(connection) {}

        // Structures do not need to have _ as a prefix
        const std::string action;
        Connection connection;
    };
}
