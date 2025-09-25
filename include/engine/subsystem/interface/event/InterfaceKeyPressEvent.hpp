#pragma once

#include "bboc/engine/event/Event.hpp"

#include <string>

namespace BBOC {
    struct InterfaceKeyPressEvent : public Event {
        InterfaceKeyPressEvent(int keyCode) :
            keyCode(keyCode) {}

        // Structures do not need to have _ as a prefix
        const int keyCode;
    };
}
