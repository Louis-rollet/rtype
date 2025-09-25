#pragma once

#include "bboc/engine/scripting/stem/ILuauStem.hpp"

#include "bboc/engine/game/Game.hpp"

namespace BBOC {
    class IGameStem : public virtual ILuauStem {
    public:
        virtual ~IGameStem() = default;

    protected:
        virtual void __game__() = 0;

    public:
        virtual std::shared_ptr<Game> getGame() = 0;
    };
};
