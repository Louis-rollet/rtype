#pragma once

#include <type_traits>
#include <functional>

namespace BBOC {
    template<typename T,
             std::enable_if_t<std::is_enum_v<T>, int> = 0>
    struct StateTransition {
        T from;
        T to;
    };

    template<typename T>
    using StateTransitionFunction = std::function<void(const StateTransition<T> &)>;

    template<typename T, typename U>
    using StateTransitionMethod = void (U::*)(const StateTransition<T> &);

    template<typename T>
    StateTransitionFunction<T> NoTransitionFunction = nullptr;

    template<typename T,
             std::enable_if_t<std::is_enum_v<T>, int> = 0>
    struct StateTransitionBehavior {
        StateTransitionFunction<T> begin = nullptr;
        StateTransitionFunction<T> end   = nullptr;
    };
};
