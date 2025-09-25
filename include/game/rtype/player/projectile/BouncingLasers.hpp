#pragma once

#include <bboc/engine/actor/Actor.hpp>

#include <bboc/engine/component/Component.hpp>

#include <bboc/engine/subsystem/interface/component/AnimatedDrawableComponent.hpp>
#include <bboc/engine/subsystem/interface/component/SoundComponent.hpp>

#include <bboc/engine/subsystem/physics/component/PhysicsComponent.hpp>
#include <bboc/engine/subsystem/physics/component/CollisionBoxComponent.hpp>

#include "bboc/engine/subsystem/physics/event/CollisionEvent.hpp"

namespace RType {
    class BouncingLasers : public BBOC::Actor {
    public:
        BouncingLasers(BBOC::UID id = 0, int xDirection = 1, int yDirection = 0);
        ~BouncingLasers();

        void setSprite(int xDirection, int yDirection);

        #if defined(BBOC_SERVER)
        void updateState(double delta) override;
        void collisionEvent(const BBOC::CollisionEvent &event);
        #endif
    private:
        std::weak_ptr<BBOC::AnimatedDrawableComponent> _BouncingLasers;
    };
}
