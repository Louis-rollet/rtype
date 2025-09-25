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
    class DobkeBullet : public BBOC::Actor {
    private:
        std::shared_ptr<BBOC::PhysicsComponent> _physics;
        double _delta = 0.;

    public:
        DobkeBullet(BBOC::UID id = 0);

        ~DobkeBullet() override;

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
