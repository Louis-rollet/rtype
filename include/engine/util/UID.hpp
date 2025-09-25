#pragma once

#include "bboc/engine/scripting/LuauArgChecker.hpp"

#include <string>
#include <limits>

#include <cstdint>

namespace BBOC {
    using UID = std::uint32_t;

    UID randomUID();
    UID fromData(const void *data, std::size_t size);
    template<typename T>
    UID fromData(T &data) {
        return fromData(&data, sizeof(data));
    }

    UID fromString(const std::string &string);

    namespace Detail {
        template<>
        struct LuauTypeCheckerModel<UID> {
            static constexpr std::string name() { return "UID"; }
            
            static bool checkType(Luau &luau, int argIndex) {
                return luau.isNumber(argIndex) &&
                       luau.toInteger(argIndex) * 1u >= std::numeric_limits<std::uint32_t>::min() &&
                       luau.toInteger(argIndex) * 1u < std::numeric_limits<std::uint32_t>::max();
            }

            static UID getValue(Luau &luau, int argIndex) { return luau.toInteger(argIndex) * 1u; }
        };
    }
}
