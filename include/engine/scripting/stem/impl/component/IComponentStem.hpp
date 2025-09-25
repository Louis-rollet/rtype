#pragma once

#include "bboc/engine/scripting/stem/ILuauStem.hpp"

#include "bboc/engine/component/Component.hpp"

#include <memory>

namespace BBOC {
    class IComponentStem : virtual public ILuauStem {
    public:
        virtual ~IComponentStem() = default;

    protected:
        virtual void __component__() = 0;

    public:
        virtual std::shared_ptr<Component> getComponent() = 0;
    };
}
