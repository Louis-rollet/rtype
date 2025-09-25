#pragma once

#include <vector>
#include <cstdint>

namespace BBOC {
    struct PacketFragmentDto
    {
        std::int32_t packetId;
        std::int32_t fragmentId;
    };

    struct MissingPacketDto
    {
        std::vector<PacketFragmentDto> missingPackets;
        uint32_t lastReceivedPacket;
    };
}
