#pragma once

#include "bboc/engine/scripting/stem/LuauStem.hpp"
#include "bboc/engine/scripting/stem/impl/actor/ActorStem.hpp"

#include "bboc/engine/scripting/stem/impl/LuauObject.hpp"

namespace RType {
    class PlayerStem : public BBOC::ActorStem {
        friend class CollisionEvent;

    public:
        PlayerStem(BBOC::Luau &context);

    private:
        void __actor__() override;

    private:
    };;
};
