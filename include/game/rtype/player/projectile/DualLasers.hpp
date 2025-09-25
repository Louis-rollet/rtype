#pragma once

#include <bboc/engine/actor/Actor.hpp>

#include <bboc/engine/component/Component.hpp>

#include <bboc/engine/subsystem/interface/component/AnimatedDrawableComponent.hpp>
#include <bboc/engine/subsystem/interface/component/SoundComponent.hpp>

#include <bboc/engine/subsystem/physics/component/PhysicsComponent.hpp>
#include <bboc/engine/subsystem/physics/component/CollisionBoxComponent.hpp>

#include "bboc/engine/subsystem/physics/event/CollisionEvent.hpp"

namespace RType {
    class DualLasers : public BBOC::Actor {
    public:
        DualLasers(BBOC::UID id = 0, bool direction = true);
        ~DualLasers();

        void setSprite(bool direction);

        #if defined(BBOC_SERVER)
        void updateState(double delta) override;
        void collisionEvent(const BBOC::CollisionEvent &event);
        #endif
    private:
        std::weak_ptr<BBOC::AnimatedDrawableComponent> _DualLasers;
    };
}
