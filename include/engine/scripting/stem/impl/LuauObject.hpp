#pragma once

#include "bboc/engine/scripting/Luau.hpp"

#include "bboc/engine/actor/Actor.hpp"
#include "bboc/engine/world/World.hpp"
#include "bboc/engine/game/Game.hpp"

namespace BBOC
{
    template<typename TObject, typename TStem>
    class LuauObject : public TObject
    {
    public:
        LuauObject(Luau &luauContext, TStem &stemObject) : TObject(),
            _luauContext(luauContext),
            _stemObject(stemObject)
        {}

        ~LuauObject() = default;

        virtual void updateState(double delta) override {
            this->_stemObject.pushSelf();
            this->_luauContext.getField(-1, "updateState");

            if (this->_luauContext.isNil(-1)) {
                this->_luauContext.pop(2);
                return;
            }

            this->_luauContext.pushValue(-2);
            this->_luauContext.pushDouble(delta);
            this->_luauContext.call(2, 0);
            this->_luauContext.pop(1);
        }

    private:
        Luau &_luauContext;
        TStem &_stemObject;
    };

    class ActorStem;
    class WorldStem;
    class GameStem;

    using LuauActor = LuauObject<Actor, ActorStem>;
    using LuauWorld = LuauObject<World, WorldStem>;
    using LuauGame = LuauObject<Game, GameStem>;
} // BBOC
