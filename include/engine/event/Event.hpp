#pragma once

#include "bboc/engine/event/IEvent.hpp"

namespace BBOC {
    struct Event : public IEvent {
        virtual ~Event() = default;

        virtual void translate([[maybe_unused]] Luau &context) const override {
            context.error("Unimplemented event translation method");
        }
    };
};
