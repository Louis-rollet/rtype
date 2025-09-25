#pragma once

#include "bboc/engine/event/Event.hpp"

#include "bboc/engine/scripting/stem/impl/LuauObject.hpp"

namespace RType {
    struct ChangeWorldEvent : public BBOC::Event {
        ChangeWorldEvent(int WorldIndex) : worldIndex(WorldIndex)
        {}

        void translate([[maybe_unused]] BBOC::Luau &context) const override {
        }

        int worldIndex;
    };
};
