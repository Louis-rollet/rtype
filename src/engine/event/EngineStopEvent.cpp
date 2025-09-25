#include "bboc/engine/event/EngineStopEvent.hpp"

namespace BBOC {
    void EngineStopEvent::translate([[maybe_unused]] Luau &context) const {
        context.createTable(0, 0);
    }
};
