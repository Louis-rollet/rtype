#include "bboc/engine/event/EventHandler.hpp"

namespace BBOC {
    bool operator==(const EventHandlerFunction<Event> &lhs,
                    const EventHandlerFunction<Event> &rhs) {
        return lhs.target_type() == rhs.target_type() &&
               lhs.target<void>() == rhs.target<void>();
    }
}
