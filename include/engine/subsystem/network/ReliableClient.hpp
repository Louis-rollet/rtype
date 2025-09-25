#pragma once

#include <vector>
#include <optional>
#include <set>
#include <map>

#include "bboc/engine/subsystem/network/Packet.hpp"

namespace BBOC {
    struct ReliableClient
    {
        std::map<std::int32_t, std::vector<std::optional<Packet>>> sentPackets;
        std::map<std::int32_t, std::vector<std::optional<Packet>>> pendingPackets;
        std::map<std::int32_t, std::set<std::int32_t>> missingPackets;
        std::int32_t lastReceivedPacket = 0;
#if defined(BBOC_SERVER)
        std::int32_t lastHandledPacket = 0;
#else
        std::int32_t lastHandledPacket = -1;
#endif
        bool connected = false;
    };
}
