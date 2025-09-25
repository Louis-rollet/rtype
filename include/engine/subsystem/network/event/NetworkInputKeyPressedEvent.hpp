#pragma once

#include <utility>

#include "bboc/engine/event/Event.hpp"
#include "bboc/engine/subsystem/network/Connection.hpp"

namespace BBOC
{
    struct NetworkInputKeyPressedEvent : public Event
    {
        NetworkInputKeyPressedEvent(int keyCode, Connection connection)
            : keyCode(keyCode), connection(connection)
        {}

        int keyCode;
        Connection connection;
    };
} // BBOC
