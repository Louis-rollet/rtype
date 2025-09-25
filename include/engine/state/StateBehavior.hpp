#pragma once

#include <functional>

namespace BBOC {
    using StateBehaviorFunction = std::function<void()>;

    template<typename T>
    using StateBehaviorMethod = void (T::*)();

    using StateBehaviorUpdateFunction = std::function<void(double)>;

    template<typename T>
    using StateBehaviorUpdateMethod = void (T::*)(double);

    struct StateBehavior {
        StateBehaviorFunction begin  = nullptr;
        StateBehaviorFunction end    = nullptr;

        StateBehaviorUpdateFunction update = nullptr;
    };
};
