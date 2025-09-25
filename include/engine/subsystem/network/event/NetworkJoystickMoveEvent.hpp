#pragma once

#include <utility>

#include "bboc/engine/event/Event.hpp"
#include "bboc/engine/subsystem/network/Connection.hpp"

namespace BBOC
{
    struct NetworkJoystickMoveEvent : public Event
    {
        NetworkJoystickMoveEvent(int joystickId, int axis, float position, Connection connection) :
            joystickId(joystickId), axis(axis), position(position), connection(std::move(connection)) {}

        const int joystickId;
        const int axis;
        const float position;
        Connection connection;
    };
} // BBOC
