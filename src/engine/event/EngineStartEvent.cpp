#include "bboc/engine/event/EngineStartEvent.hpp"

namespace BBOC {
    void EngineStartEvent::translate([[maybe_unused]] Luau &context) const {
        context.createTable(0, 0);
    }
};
