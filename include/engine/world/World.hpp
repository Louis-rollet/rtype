#pragma once

#include "bboc/engine/actor/Actor.hpp"
#include "bboc/engine/world/Camera.hpp"

#include "bboc/engine/game/event/ActorAddedEvent.hpp"
#include "bboc/engine/game/event/ActorDeletedEvent.hpp"

#include "bboc/engine/util/UID.hpp"

#include <unordered_map>
#include <memory>
#include <set>
#include <mutex>

namespace BBOC {
    class Engine;

    class World : public std::enable_shared_from_this<World> {
    public:
        World(UID id = BBOC::randomUID());
    
        UID getUID() const;

        template<typename T>
        std::weak_ptr<T> addActor(std::shared_ptr<T> &&actor) {
            return std::static_pointer_cast<T>(
                this->addActor(std::static_pointer_cast<Actor>(actor)).lock()
            );
        }

        template<typename T, typename... Args>
        std::weak_ptr<T> addActor(Args &&...args) {
            return std::static_pointer_cast<T>(
                this->addActor(std::make_shared<T>(std::forward<Args>(args)...)).lock()
            );
        }

        std::weak_ptr<Actor> addActor(std::shared_ptr<Actor> &&actor);

        std::weak_ptr<Actor> getActor(UID id);
        std::unordered_map<UID, std::shared_ptr<Actor>> getActors();
        std::vector<UID> getActorOrder();
        void deleteActor(UID id);
        bool hasActor(UID id);

        Camera & getCamera();

        void update(double delta);
        virtual void updateState([[maybe_unused]] double delta) {};

        virtual void initialize() {};

    private:
        void insertNewActors();
        void deleteOldActors();

    private:
        UID _id;

        std::unordered_map<UID, std::shared_ptr<Actor>> _actors;
        std::vector<UID>                                _actorsOrder;

        std::unordered_map<UID, std::shared_ptr<Actor>> _actorsToCreate;
        std::vector<UID>                                _actorsToCreateOrder;

        std::set<UID>                                   _actorsToDelete;
        std::mutex                                      _accessMutex;

        std::shared_ptr<Camera> _camera;
    };
}
