#pragma once

#include <utility>

#include "bboc/engine/event/Event.hpp"
#include "bboc/engine/subsystem/network/Connection.hpp"

namespace BBOC
{
    struct NetworkInputKeyReleasedEvent : public Event
    {
        NetworkInputKeyReleasedEvent(int keyCode, Connection connection)
            : keyCode(keyCode), connection(connection)
        {}

        int keyCode;
        Connection connection;
    };
} // BBOC
