#pragma once

#include "bboc/engine/scripting/Luau.hpp"

namespace BBOC {
    struct IEvent {
        virtual ~IEvent() = default;

        virtual void translate([[maybe_unused]] Luau &context) const = 0;
    };
};
