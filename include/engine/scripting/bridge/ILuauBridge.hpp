#pragma once

#include "bboc/engine/scripting/Luau.hpp"

namespace BBOC {
    class ILuauBridge {
    public:
        virtual ~ILuauBridge() = default;

        [[nodiscard]] virtual const std::string & getTypeName() const = 0;
    };
}
