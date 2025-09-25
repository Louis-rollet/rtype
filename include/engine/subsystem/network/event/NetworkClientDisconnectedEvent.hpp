#pragma once

#include <utility>

#include "bboc/engine/event/Event.hpp"
#include "bboc/engine/subsystem/network/Connection.hpp"

namespace BBOC
{
    struct NetworkClientDisconnectedEvent : public Event
    {
        explicit NetworkClientDisconnectedEvent(Connection connection) : connection(connection)
        {}

        Connection connection;
    };
} // BBOC
