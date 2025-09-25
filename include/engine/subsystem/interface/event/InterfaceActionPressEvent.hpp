#pragma once

#include "bboc/engine/event/Event.hpp"

#include <string>

namespace BBOC {
    struct InterfaceActionPressEvent : public Event {
        InterfaceActionPressEvent(std::string action, Connection connection) :
            action(action), connection(connection) {}

        // Structures do not need to have _ as a prefix
        const std::string action;
        Connection connection;
    };
}
