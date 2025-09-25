#include "bboc/engine/scripting/stem/impl/world/WorldStem.hpp"

#include "bboc/engine/scripting/stem/impl/actor/ActorStem.hpp"
#include "bboc/engine/scripting/stem/impl/world/CameraStem.hpp"
#include "bboc/engine/scripting/stem/impl/LuauObject.hpp"

namespace BBOC
{
    WorldStem::WorldStem(BBOC::Luau &context) :
        LuauStem(context, "World")
    {
        this->map("getUID", &WorldStem::getUID);

        this->map("addActor", &WorldStem::addActor);
        this->map("deleteActor", &WorldStem::deleteActor);
        this->map("hasActor", &WorldStem::hasActor);
        this->map("getActor", &WorldStem::getActor);

        this->map("getActors", &WorldStem::getActors);

        this->map("getCamera", &WorldStem::getCamera);

        this->seal();
    }

    void WorldStem::__init__()
    {
        this->__world__();

        if (!this->_world) {
            throw LuauBridgeException(
                std::format(
                    "World '{}' has not set its internal C++ representation in __world__",
                    this->getTypeName()
                )
            );
        }
    }

    void WorldStem::__world__()
    {
        BBOC_LUAU_STEM_ARGCHECK(WorldStem);

        this->setWorld<LuauWorld>(this->l(), *this);
    }

    int WorldStem::getUID()
    {
        BBOC_LUAU_STEM_ARGCHECK(WorldStem);

        this->l().pushInteger(this->_world->getUID());
        return 1;
    }

    int WorldStem::addActor()
    {
        auto values = BBOC_LUAU_STEM_ARGCHECK(WorldStem, LuauStem<ActorStem> &);

        auto &actor = dynamic_cast<ActorStem &>(std::get<1>(values));
        this->_world->addActor(actor.getActor());

        return 1;
    }

    int WorldStem::deleteActor()
    {
        auto values = BBOC_LUAU_STEM_ARGCHECK(WorldStem, int);

        int id = std::get<1>(values);

        this->_world->deleteActor(id);
        return 0;
    }

    int WorldStem::hasActor()
    {
        auto values = BBOC_LUAU_STEM_ARGCHECK(WorldStem, int);

        int id = std::get<1>(values);

        this->l().pushBoolean(this->_world->hasActor(id));
        return 1;
    }

    int WorldStem::getActor()
    {
        auto values = BBOC_LUAU_STEM_ARGCHECK(WorldStem, int);

        int id = std::get<1>(values);

        std::weak_ptr<Actor> weakActor = this->_world->getActor(id);
        std::shared_ptr<Actor> actor = weakActor.lock();
        if (actor == nullptr) {
            this->l().pushNil();
            return 1;
        }

        ActorStem *actorStem = makeInstance<ActorStem>(this->l(), "Actor", 0);
        actorStem->setActor(actor);
        return 0;
    }

    int WorldStem::getActors()
    {
        BBOC_LUAU_STEM_ARGCHECK(WorldStem);

        std::unordered_map<UID, std::shared_ptr<Actor>> actors = this->_world->getActors();
        std::vector<UID> actorOrders = this->_world->getActorOrder();

        this->l().createTable(0, actorOrders.size());

        for (UID actorID : actorOrders) {
            this->l().pushInteger(1 + this->l().length(-1));

            ActorStem *actorStem = makeInstance<ActorStem>(this->l(), "Actor", 0);
            actorStem->setActor(actors.at(actorID));

            this->l().setTable(-3);
        }

        return 1;
    }

    int WorldStem::getCamera()
    {
        BBOC_LUAU_STEM_ARGCHECK(WorldStem);

        CameraStem *cameraStem = makeInstance<CameraStem>(this->l(), "Camera", 0);
        cameraStem->setCamera(&this->_world->getCamera());
        return 1;
    }
}
