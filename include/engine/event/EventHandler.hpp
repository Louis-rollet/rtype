#pragma once

#include "bboc/engine/event/Event.hpp"

#include <functional>

namespace BBOC {
    template<typename T>
    using EventLike = std::enable_if_t<std::is_base_of_v<Event, T>, int>;

    template<typename T, typename U, EventLike<T> = 0>
    using EventHandlerMethod = void (U::*)(const T &);

    template<typename T, EventLike<T> = 0>
    using EventHandlerFunction = std::function<void(const T &event)>;

    bool operator==(const EventHandlerFunction<Event> &lhs,
                    const EventHandlerFunction<Event> &rhs);
};
