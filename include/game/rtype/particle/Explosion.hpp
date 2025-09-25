#pragma once

#include <bboc/engine/actor/Actor.hpp>

#include <bboc/engine/component/Component.hpp>

#include <bboc/engine/subsystem/interface/component/AnimatedDrawableComponent.hpp>
#include <bboc/engine/subsystem/interface/component/SoundComponent.hpp>

#include "bboc/engine/subsystem/physics/event/CollisionEvent.hpp"
#include "bboc/engine/game/event/ActorAddedEvent.hpp"

namespace RType {
    class Explosion : public BBOC::Actor {
    private:
        std::shared_ptr<BBOC::AnimatedDrawableComponent> _animation;
        int explosionId = 0;
    public:
        Explosion(BBOC::UID id = 0, int explosionId = 0, BBOC::Vector2d position = BBOC::Vector2d(0., 0.));

        #if defined(BBOC_SERVER)
        void updateState(double delta) override;
        #endif
    };
}
