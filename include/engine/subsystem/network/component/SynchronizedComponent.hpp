#pragma once

#include "bboc/engine/subsystem/network/component/SynchronizedObject.hpp"
#include "bboc/engine/component/Component.hpp"
#include <vector>

namespace BBOC
{
    template <typename T>
    class SynchronizedComponent : public Component, public SynchronizedObject<T>
    {
    public:
        SynchronizedComponent(T &&value) : SynchronizedObject<T>(std::move(value)) {}
        SynchronizedComponent() = default;
    };
} // BBOC
