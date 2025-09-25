#pragma once

#include "bboc/engine/scripting/stem/LuauStem.hpp"
#include "bboc/engine/scripting/stem/impl/world/IWorldStem.hpp"

#include "bboc/engine/world/World.hpp"

namespace BBOC
{
    class WorldStem : public LuauStem<WorldStem>, public virtual IWorldStem
    {
        friend class GameStem;

    public:
        WorldStem(Luau &context);

    protected:
        virtual void __world__() override;

        void setWorld(std::shared_ptr<World> &&world) { this->_world = std::move(world); }

        template<typename T, typename ...Args>
        void setWorld(Args &&...args) {
            this->_world = std::make_shared<T>(std::forward<Args>(args)...);
        }

    public:
        std::shared_ptr<World> getWorld() { return this->_world; }

    private:
        void __init__() override;

        int getUID();

        int addActor();
        int addNewActor();
        int deleteActor();
        int hasActor();
        int getActor();

        int getActors();

        int getCamera();

        int setCallback();

    private:
        std::shared_ptr<World> _world;
    };
} // BBOC
