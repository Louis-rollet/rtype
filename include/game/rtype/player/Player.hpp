#pragma once

#include <bboc/engine/actor/Actor.hpp>

#include <bboc/engine/component/Component.hpp>

#include <bboc/engine/subsystem/interface/component/AnimatedDrawableComponent.hpp>
#include <bboc/engine/subsystem/interface/component/TextComponent.hpp>

#include <bboc/engine/subsystem/physics/component/PhysicsComponent.hpp>
#include <bboc/engine/subsystem/physics/component/CollisionBoxComponent.hpp>

#include <bboc/engine/subsystem/interface/component/MusicComponent.hpp>

#include "bboc/engine/subsystem/network/event/NetworkInputKeyPressedEvent.hpp"
#include "bboc/engine/subsystem/network/event/NetworkInputKeyReleasedEvent.hpp"
#include "bboc/engine/subsystem/interface/event/InterfaceActionPressEvent.hpp"
#include "bboc/engine/subsystem/interface/event/InterfaceActionReleaseEvent.hpp"

#include "bboc/engine/subsystem/physics/event/CollisionEvent.hpp"
#include "bboc/game/rtype/player/projectile/PowerUp.hpp"
#include "bboc/game/rtype/player/Lives.hpp"

#include <algorithm>

namespace RType {
    class Player : public BBOC::Actor {
    public:
        Player(BBOC::UID id = 0, BBOC::UID connectionId = 0);
        ~Player();

        void setVelocity(const BBOC::Vector2d &velocity) {
            BBOC::Vector2d clampedVelocity = velocity;
            clampedVelocity.x() = std::clamp(clampedVelocity.x(), -100.0, 100.0);
            clampedVelocity.y() = std::clamp(clampedVelocity.y(), -100.0, 100.0);
            auto physicsPtr = this->_physics.lock();
            if (physicsPtr)
                physicsPtr->setVelocity(clampedVelocity);
        }

        void setGlobalCounterLives(std::weak_ptr<Lives> globalLivesCount) {
            this->_globalLivesCount = globalLivesCount;
        }

        BBOC::Vector2d getVelocity() const {
            auto physicsPtr = this->_physics.lock();
            if (!physicsPtr)
                return BBOC::Vector2d(0., 0.);
            return physicsPtr->getVelocity();
        }

        void keyPressedEvent(const BBOC::InterfaceActionPressEvent &event);
        void keyReleasedEvent(const BBOC::InterfaceActionReleaseEvent &event);

        void setPowerUp(std::weak_ptr<PowerUp> powerUp) {
            if (this->_hasPowerUp || powerUp.expired())
                return;
            this->_powerUp = powerUp;
            this->_hasPowerUp = true;
            this->reduceCollider();
        }

        std::weak_ptr<PowerUp> getPowerUp() {
            return this->_powerUp;
        }
        

        void setHasPowerUp(bool hasPowerUp) {
            this->_hasPowerUp = hasPowerUp;
        }

        bool hasPowerUp() const { return this->_hasPowerUp; }

        void reduceCollider() {
            auto collisionBoxPtr = this->_collisionBox.lock();
            if (collisionBoxPtr)
                collisionBoxPtr->setRectangle(BBOC::Rectangle2d(BBOC::Point2d(0., 0.), BBOC::Point2d(15., 15.)));
            }
        void restoreCollider() {
            auto collisionBoxPtr = this->_collisionBox.lock();
            if (collisionBoxPtr)
                collisionBoxPtr->setRectangle(BBOC::Rectangle2d(BBOC::Point2d(0., 0.), BBOC::Point2d(33., 15.)));
            }

        #if defined(BBOC_SERVER)
        void collisionEvent(const BBOC::CollisionEvent &event);
        void updateState(double delta) override;
        #endif

    private:
        std::weak_ptr<BBOC::PhysicsComponent> _physics;
        std::weak_ptr<BBOC::CollisionBoxComponent> _collisionBox;
        std::weak_ptr<BBOC::AnimatedDrawableComponent> _animation;
        std::weak_ptr<BBOC::TextComponent> _pseudo;
        std::weak_ptr<BBOC::MusicComponent> _music;
        std::weak_ptr<PowerUp> _powerUp;
        BBOC::Vector2d _velocity{0., 0.};
        BBOC::Vector2d _positionBase{0., 0.};
        BBOC::UID _connectionId;
        std::weak_ptr<Lives>_globalLivesCount;
        bool _hasPowerUp{false};
    };
}
