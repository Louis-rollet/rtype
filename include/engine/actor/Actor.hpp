#pragma once

#include "bboc/engine/component/Component.hpp"
#include "bboc/engine/component/ComponentEvent.hpp"

#include "bboc/engine/world/Camera.hpp"

#include "bboc/engine/math/Vector.hpp"

#include "bboc/engine/util/UID.hpp"

#include "bboc/engine/world/World.hpp"

#include <vector>
#include <memory>
#include <mutex>

namespace BBOC {
    using EventMethod = void (Component::*)(ComponentEvent &event);

    class World;
    
    class Actor : public std::enable_shared_from_this<Actor> {
    friend class World;
    public:
        Actor(UID id = 0) : _id(id)
        {
            if (id != 0)
                return;

            _id = BBOC::randomUID();
        }

        virtual ~Actor() = default;

    public:
        UID getUID() const;

        template<typename T, typename... Args>
        std::weak_ptr<T> addComponent(Args &&...args) {
            return std::static_pointer_cast<T>(
                this->addComponent(std::make_unique<T>(std::forward<Args>(args)...)).lock()
            );
        }
        std::weak_ptr<Component> addComponent(std::shared_ptr<Component> &&component);

        template<typename T>
        std::shared_ptr<T> getComponent() {
            std::lock_guard<std::mutex> lock(this->_accessMutex);

            for (auto &component : this->_components) {
                std::shared_ptr<T> casted = std::dynamic_pointer_cast<T>(component);

                if (casted != nullptr)
                    return casted;
            }

            return nullptr;
        }

        std::shared_ptr<Component> getComponent(std::size_t type_hash) {
            std::lock_guard<std::mutex> lock(this->_accessMutex);

            for (auto &component : this->_components) {
                std::size_t hash = typeid(*component.get()).hash_code();
                
                if (hash == type_hash)
                    return component;
            }
            return nullptr;
        }

        std::shared_ptr<Component> getComponent(UID id);

        template<typename T>
        std::vector<std::shared_ptr<T>> getComponents() {
            std::lock_guard<std::mutex> lock(this->_accessMutex);

            std::vector<std::shared_ptr<T>> components;

            for (auto &component : this->_components) {
                std::shared_ptr<T> casted = std::dynamic_pointer_cast<T>(component);

                if (casted != nullptr)
                    components.push_back(casted);
            }

            return components;
        }

        bool hasComponent(UID id);

        void update(double delta);
        virtual void updateState([[maybe_unused]] double delta) {};
        virtual void initialize([[maybe_unused]] std::shared_ptr<World> world) {};
        
        Vector2d getWorldPosition() const;
        Vector2d getCameraPosition(Camera &camera) const;
        void setWorldPosition(Vector2d position);

        Vector2d getScale() const;
        void setScale(Vector2d scale);
        double getRotation() const;
        void setRotation(double rotation);

        bool isFollowingCamera() const;
        void setFollowCamera(bool followCamera);

    private:
        UID _id;

        Vector2d _position{0., 0.};
        Vector2d _scale{1., 1.};
        double _rotation = 0;

        bool _followCamera = false;

        std::vector<std::shared_ptr<Component>> _components;
        std::mutex _accessMutex;
    };

    template<typename T>
    using ActorLike = std::enable_if_t<std::is_base_of_v<Actor, T>, T>;
}
