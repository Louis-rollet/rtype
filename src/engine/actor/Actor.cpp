#include "bboc/engine/actor/Actor.hpp"

#include "bboc/engine/Engine.hpp"

namespace BBOC {
    UID Actor::getUID() const {
        return this->_id;
    }

    std::weak_ptr<Component> Actor::addComponent(std::shared_ptr<Component> &&component) {
        std::lock_guard<std::mutex> lock(this->_accessMutex);

        this->_components.push_back(std::move(component));
        return this->_components.back();
    }

    void Actor::update(double delta) {
        for (auto &component : this->_components) {
            if (!component->isEnabled())
                continue;

            std::shared_ptr<Actor> self = this->shared_from_this();

            component->update(self, delta);
            BBOC::engine->getSubsystemManager().propagate(self, component);
        }

        this->updateState(delta);
    }

    Vector2d Actor::getWorldPosition() const
    {
        return this->_position;
    }

    Vector2d Actor::getCameraPosition(Camera &camera) const {
        Vector2d position = this->getWorldPosition();

        if (!this->_followCamera) {
            position -= camera.getPosition();
        }

        return position;
    }

    void Actor::setWorldPosition(Vector2d position)
    {
        _position = position;
    }

    Vector2d Actor::getScale() const
    {
        return _scale;
    }

    void Actor::setScale(Vector2d scale)
    {
        _scale = scale;
    }

    double Actor::getRotation() const
    {
        return _rotation;
    }

    void Actor::setRotation(double rotation)
    {
        _rotation = rotation;
    }

    bool Actor::isFollowingCamera() const
    {
        return _followCamera;
    }

    void Actor::setFollowCamera(bool followingCamera)
    {
        _followCamera = followingCamera;
    }

    std::shared_ptr<Component> Actor::getComponent(UID id)
    {
        std::lock_guard<std::mutex> lock(this->_accessMutex);

        for (auto &component : this->_components) {
            if (component->getUID() == id)
                return component;
        }

        return nullptr;
    }

    bool Actor::hasComponent(UID id)
    {
        std::lock_guard<std::mutex> lock(this->_accessMutex);

        for (auto &component : this->_components) {
            if (component->getUID() == id)
                return true;
        }

        return false;
    }
}
