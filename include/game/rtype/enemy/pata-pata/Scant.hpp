#include <bboc/engine/actor/Actor.hpp>

#include <bboc/engine/component/Component.hpp>

#include <bboc/engine/subsystem/interface/component/AnimatedDrawableComponent.hpp>

#include <bboc/engine/subsystem/physics/component/PhysicsComponent.hpp>
#include <bboc/engine/subsystem/physics/component/CollisionBoxComponent.hpp>

#include "bboc/engine/subsystem/physics/event/CollisionEvent.hpp"
#include "bboc/engine/subsystem/physics/PhysicsSubsystem.hpp"

#include "bboc/engine/game/event/ActorAddedEvent.hpp"


#include <bboc/engine/subsystem/interface/component/MusicComponent.hpp>

#include <algorithm>

namespace RType {
    class Scant : public BBOC::Actor {
    public:
        Scant(BBOC::UID id = 0);

        ~Scant() override;


        void setVelocity(const BBOC::Vector2d &velocity);

        BBOC::Vector2d getVelocity() const;

        #if defined(BBOC_SERVER)
        void updateState(double delta) override;
        void collisionEvent(const BBOC::CollisionEvent &event);
        void initialize(std::shared_ptr<BBOC::World> world) override;
        #endif

    private:
        int _hp;
        std::weak_ptr<BBOC::PhysicsComponent> _physics;
        BBOC::Vector2d _origin;
        double _delta{0.};
    };
}
