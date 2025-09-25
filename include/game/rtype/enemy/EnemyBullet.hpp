#pragma once

#include <bboc/engine/actor/Actor.hpp>

#include <bboc/engine/component/Component.hpp>

#include <bboc/engine/subsystem/interface/component/AnimatedDrawableComponent.hpp>
#include <bboc/engine/subsystem/interface/component/SoundComponent.hpp>

#include <bboc/engine/subsystem/physics/component/PhysicsComponent.hpp>
#include <bboc/engine/subsystem/physics/component/CollisionBoxComponent.hpp>

#include "bboc/engine/subsystem/physics/event/CollisionEvent.hpp"
#include "bboc/engine/game/event/ActorAddedEvent.hpp"

namespace RType {
    class EnemyBullet : public BBOC::Actor {
    private:
        static BBOC::Resource PLAYER_SPRITESHEET;
        static BBOC::Resource SHOOT_SFX;

        std::shared_ptr<BBOC::PhysicsComponent> _physics;

    public:
        EnemyBullet(BBOC::UID id = 0);

        #if defined(BBOC_SERVER)
        void updateState(double delta) override;
        void collisionEvent(const BBOC::CollisionEvent &event);
        void initialize(std::shared_ptr<BBOC::World> world) override;
        #endif

        void setVelocity(const BBOC::Vector2d &velocity) {
            this->_physics->setVelocity(velocity);
        }
    };
}
