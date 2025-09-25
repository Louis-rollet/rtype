#include "bboc/engine/scripting/stem/impl/game/GameStem.hpp"

#include "bboc/engine/scripting/stem/impl/LuauObject.hpp"
#include "bboc/engine/scripting/stem/impl/world/WorldStem.hpp"

namespace BBOC
{
    GameStem::GameStem(Luau &context) : LuauStem(context, "Game")
    {
        this->map("addWorld", &GameStem::addWorld);
        this->map("getWorld", &GameStem::getWorld);
        this->map("hasWorld", &GameStem::hasWorld);
        this->map("deleteWorld", &GameStem::deleteWorld);

        this->map("setActiveWorld", &GameStem::setActiveWorld);
        this->map("getActiveWorld", &GameStem::getActiveWorld);
        this->map("hasActiveWorld", &GameStem::hasActiveWorld);

        this->seal();
    }

    void GameStem::__init__() {
        this->__game__();

        if (!this->_game) {
            throw LuauBridgeException(
                std::format(
                    "Game '{}' has not set its internal C++ representation in __game__",
                    this->getTypeName()
                )
            );
        }
    }

    void GameStem::__game__()
    {
        BBOC_LUAU_STEM_ARGCHECK(GameStem);

        this->setGame<LuauGame>(this->l(), *this);
    }

    int GameStem::addWorld()
    {
        auto values = BBOC_LUAU_STEM_ARGCHECK(GameStem, LuauStem<WorldStem> &);

        auto &world = dynamic_cast<WorldStem &>(std::get<1>(values));

        this->_game->addWorld(world.getWorld());
        this->l().insert(2);

        return 1;
    }

    int GameStem::getWorld()
    {
        auto values = BBOC_LUAU_STEM_ARGCHECK(GameStem, int);

        int id = std::get<1>(values);

        std::weak_ptr<World> weakWorld = this->_game->getWorld(id);
        std::shared_ptr<World> world = weakWorld.lock();
        if (!world) {
            this->l().pushNil();
            return 1;
        }

        WorldStem *worldStem = makeInstance<WorldStem>(this->l(), "World", 0);
        worldStem->setWorld(std::move(world));
        return 1;
    }

    int GameStem::hasWorld()
    {
        auto values = BBOC_LUAU_STEM_ARGCHECK(GameStem, int);

        int id = std::get<1>(values);

        this->l().pushBoolean(this->_game->hasWorld(id));
        return 1;
    }

    int GameStem::deleteWorld()
    {
        auto values = BBOC_LUAU_STEM_ARGCHECK(GameStem, int);

        int id = std::get<1>(values);

        this->_game->deleteWorld(id);
        return 0;
    }

    int GameStem::setActiveWorld()
    {
        auto values = BBOC_LUAU_STEM_ARGCHECK(GameStem, int);

        int id = std::get<1>(values);

        this->_game->setActiveWorld(id);
        return 0;
    }

    int GameStem::getActiveWorld()
    {
        BBOC_LUAU_STEM_ARGCHECK(GameStem);

        if (!this->_game->hasActiveWorld()) {
            this->l().pushNil();
            return 1;
        }

        std::weak_ptr<World> weakWorld = this->_game->getActiveWorld();
        std::shared_ptr<World> world = weakWorld.lock();

        WorldStem *worldStem = makeInstance<WorldStem>(this->l(), "World", 0);
        worldStem->setWorld(std::move(world));
        return 1;
    }

    int GameStem::hasActiveWorld()
    {
        BBOC_LUAU_STEM_ARGCHECK(GameStem);

        this->l().pushBoolean(this->_game->hasActiveWorld());
        return 1;
    }
}
