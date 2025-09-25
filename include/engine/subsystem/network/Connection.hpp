#pragma once

#include "bboc/engine/util/UID.hpp"

#include <asio.hpp>
#include <chrono>

namespace BBOC {
    struct Connection {
        asio::ip::udp::endpoint endpoint;
        std::chrono::time_point<std::chrono::steady_clock> lastSeen;
        UID id;
        bool valid;
    };
}
