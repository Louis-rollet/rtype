#pragma once

#include "bboc/engine/event/Event.hpp"

#include <string>

namespace BBOC {
    struct InterfaceJoystickMoveEvent : public Event {
        InterfaceJoystickMoveEvent(int joystickId, int axis, float position) : joystickId(joystickId), axis(axis), position(position) {}

        // Structures do not need to have _ as a prefix
        const int joystickId;
        const int axis;
        const float position;
    };
}
