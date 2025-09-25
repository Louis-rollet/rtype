#pragma once

#include "bboc/engine/event/Event.hpp"

namespace BBOC {
    struct EngineStartEvent : public Event {
        EngineStartEvent() = default;

        void translate([[maybe_unused]] Luau &context) const override;
    };
};
