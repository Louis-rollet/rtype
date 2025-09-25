#pragma once

#include <bboc/engine/actor/Actor.hpp>

#include <bboc/engine/component/Component.hpp>

#include <bboc/engine/subsystem/interface/component/AnimatedDrawableComponent.hpp>
#include <bboc/engine/subsystem/interface/component/SoundComponent.hpp>

#include <bboc/engine/subsystem/physics/component/PhysicsComponent.hpp>
#include <bboc/engine/subsystem/physics/component/CollisionBoxComponent.hpp>

#include "bboc/engine/subsystem/physics/event/CollisionEvent.hpp"

namespace RType {
    class Bullet : public BBOC::Actor {
    private:
        static BBOC::Resource PLAYER_SPRITESHEET;
        static BBOC::Resource SHOOT_SFX;

    public:
        Bullet(BBOC::UID id = 0);

        ~Bullet() override;

        #if defined(BBOC_SERVER)
        void updateState(double delta) override;
        void collisionEvent(const BBOC::CollisionEvent &event);
        #endif
    };
}
