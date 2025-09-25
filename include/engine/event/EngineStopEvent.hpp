#pragma once

#include "bboc/engine/event/Event.hpp"

namespace BBOC {
    struct EngineStopEvent : public Event {
        EngineStopEvent() = default;

        void translate([[maybe_unused]] Luau &context) const override;
    };
};
