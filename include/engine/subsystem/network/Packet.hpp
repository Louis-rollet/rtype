#pragma once

#include <vector>
#include <cstdint>
#include <rfl/Bytestring.hpp>

namespace BBOC
{
    struct Packet
    {
        std::size_t type;
        std::int32_t order;
        std::uint8_t index;
        std::uint8_t count;
        std::uint32_t checksum;
        rfl::Bytestring data;
    };
}
