#pragma once

#include "bboc/engine/scripting/stem/LuauStem.hpp"
#include "bboc/engine/scripting/stem/impl/game/IGameStem.hpp"

#include "bboc/engine/game/Game.hpp"

namespace BBOC
{
    class GameStem : public LuauStem<GameStem>, public virtual IGameStem
    {
        friend class EngineBridge;

    public:
        GameStem(Luau &context);

    protected:
        virtual void __game__() override;

        void setGame(std::shared_ptr<Game> &&game) { this->_game = std::move(game); }

        template<typename T, typename ...Args>
        void setGame(Args &&...args) {
            this->_game = std::make_shared<T>(std::forward<Args>(args)...);
        }

    public:
        virtual std::shared_ptr<Game> getGame() override { return this->_game; }

    private:
        void __init__() override;

        int addWorld();
        int getWorld();
        int hasWorld();
        int deleteWorld();

        int setActiveWorld();
        int getActiveWorld();
        int hasActiveWorld();

        int setCallback();

    private:
        std::shared_ptr<Game> _game;
    };
} // BBOC
