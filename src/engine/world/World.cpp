#include "bboc/engine/world/World.hpp"

#include "bboc/engine/Engine.hpp"

#include <memory>

namespace BBOC {
    World::World(UID id) :
        _id(id),
        _camera(std::make_shared<Camera>()) {}
    
    UID World::getUID() const {
        return this->_id;
    }

    std::weak_ptr<Actor> World::addActor(std::shared_ptr<Actor> &&actor) {
        UID id = actor->getUID();

        {
            std::lock_guard<std::mutex> lock(this->_accessMutex);
            
            if (this->_actorsToCreate.contains(id))
                return this->_actorsToCreate.at(id);
            if (this->_actorsToDelete.contains(id))
                this->_actorsToDelete.erase(id);
            else if (this->_actors.contains(id))
                return this->_actors.at(id);

            this->_actorsToCreate.emplace(id, std::move(actor));
            this->_actorsToCreateOrder.push_back(id);
        }
        engine->getEventBus().emit<ActorAddedEvent>(actor, this->_id);

        std::shared_ptr<Actor> addedActor = this->_actorsToCreate.at(id);
        addedActor->initialize(this->shared_from_this());
        return addedActor;
    }

    std::weak_ptr<Actor> World::getActor(UID id) {
        {
            std::lock_guard<std::mutex> lock(this->_accessMutex);

            if (this->_actorsToCreate.contains(id))
                return this->_actorsToCreate.at(id);
            if (this->_actorsToDelete.contains(id))
                return std::weak_ptr<Actor>();
        }

        return this->_actors.at(id);
    }

    std::unordered_map<UID, std::shared_ptr<Actor>> World::getActors() {
        std::lock_guard<std::mutex> lock(this->_accessMutex);

        std::unordered_map<UID, std::shared_ptr<Actor>> actors = this->_actors;

        actors.insert(this->_actorsToCreate.begin(), this->_actorsToCreate.end());
        std::erase_if(actors, [this](const std::pair<UID, std::shared_ptr<Actor>> &actor) {
            return this->_actorsToDelete.contains(actor.first);
        });

        return actors;
    }

    std::vector<UID> World::getActorOrder() {
        std::vector<UID> actorsOrder;

        {
            std::lock_guard<std::mutex> lock(this->_accessMutex);
            actorsOrder = this->_actorsOrder;
        }

        std::erase_if(actorsOrder, [this](UID id) { return this->_actorsToDelete.contains(id); });

        return actorsOrder;
    }

    void World::deleteActor(UID id) {
        {
            std::lock_guard<std::mutex> lock(this->_accessMutex);

            if (this->_actorsToCreate.contains(id)) {
                this->_actorsToCreate.erase(id);
                std::erase_if(this->_actorsToCreateOrder, [id](UID actorId) { return actorId == id; });
            }
            this->_actorsToDelete.emplace(id);
        }

        engine->getEventBus().emit<ActorDeletedEvent>(id, this->_id);
    }

    bool World::hasActor(UID id) {
        {
            std::lock_guard<std::mutex> lock(this->_accessMutex);

            if (this->_actorsToCreate.contains(id))
                return true;
            else if (this->_actorsToDelete.contains(id))
                return false;
        }

        return this->_actors.contains(id);
    }

    Camera & World::getCamera() {
        return *this->_camera;
    }

    void World::insertNewActors() {
        std::unordered_map<UID, std::shared_ptr<Actor>> actorsToCreate;
        std::vector<UID> actorsToCreateOrder;

        {
            std::lock_guard<std::mutex> lock(this->_accessMutex);
            actorsToCreate.swap(this->_actorsToCreate);
            actorsToCreateOrder.swap(this->_actorsToCreateOrder);
        }

        for (auto &id : actorsToCreateOrder) {
            std::shared_ptr<Actor> actor = actorsToCreate.at(id);
            this->_actorsOrder.push_back(id);
            this->_actors.emplace(id, std::move(actor));
        }
    }

    void World::deleteOldActors() {
        std::set<UID> actorsToDelete;

        {
            std::lock_guard<std::mutex> lock(this->_accessMutex);
            actorsToDelete.swap(this->_actorsToDelete);
        }

        for (UID id : actorsToDelete) {
            this->_actors.erase(id);
            std::erase_if(this->_actorsOrder, [id](UID actorId) { return actorId == id; });
        }
    }

    void World::update(double delta) {
        this->insertNewActors();

        for (UID id : this->_actorsOrder) {
            if (this->_actorsToDelete.contains(id))
                continue;

            std::shared_ptr<Actor> &actor = this->_actors.at(id);
            BBOC::engine->getSubsystemManager().propagate(actor);
            actor->update(delta);
        }

        this->updateState(delta);
        this->deleteOldActors();
    }
};
