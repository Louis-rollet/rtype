#pragma once

#include <vector>
#include <rfl/bson.hpp>

namespace BBOC
{
    class RawSerializableObject
    {
    public:
        ~RawSerializableObject() = default;

        [[nodiscard]] virtual rfl::Bytestring serialize() const = 0;
        virtual void deserialize(const rfl::Bytestring &data) = 0;
    };
} // BBOC
