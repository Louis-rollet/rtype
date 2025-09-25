#pragma once

#include "bboc/engine/scripting/stem/ILuauStem.hpp"

#include "bboc/engine/actor/Actor.hpp"

namespace BBOC {
    class IActorStem : virtual public ILuauStem {
    public:
        virtual ~IActorStem() = default;

    protected:
        virtual void __actor__() = 0;

    public:
        virtual std::shared_ptr<Actor> getActor() = 0;
    };
};
