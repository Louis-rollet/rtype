#pragma once

#include "bboc/engine/event/Event.hpp"

#include <string>

namespace BBOC {
    struct InterfaceKeyReleaseEvent : public Event {
        InterfaceKeyReleaseEvent(int keyCode) :
            keyCode(keyCode) {}

        // Structures do not need to have _ as a prefix
        const int keyCode;
    };
}
