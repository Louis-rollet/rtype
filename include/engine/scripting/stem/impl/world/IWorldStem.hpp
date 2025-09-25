#pragma once

#include "bboc/engine/scripting/stem/ILuauStem.hpp"

#include "bboc/engine/world/World.hpp"

namespace BBOC {
    class IWorldStem : public virtual ILuauStem {
    public:
        virtual ~IWorldStem() = default;

    protected:
        virtual void __world__() = 0;

    public:
        virtual std::shared_ptr<World> getWorld() = 0;
    };
};
