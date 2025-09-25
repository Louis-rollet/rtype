#include <bboc/engine/actor/Actor.hpp>

#include <bboc/engine/component/Component.hpp>

#include <bboc/engine/subsystem/interface/component/AnimatedDrawableComponent.hpp>

#include <bboc/engine/subsystem/physics/component/PhysicsComponent.hpp>
#include <bboc/engine/subsystem/physics/component/CollisionBoxComponent.hpp>

#include "bboc/engine/subsystem/physics/event/CollisionEvent.hpp"
#include "bboc/engine/game/event/ActorAddedEvent.hpp"

#include <bboc/engine/subsystem/interface/component/MusicComponent.hpp>

namespace RType {
    class GomanderBodyPart;

    class Gomander : public BBOC::Actor {
    public:
        Gomander(BBOC::UID id = 0);

        ~Gomander() override;

        void setSprite();

        void takeDamage(int damage);

        #if defined(BBOC_SERVER)
        void collisionEvent(const BBOC::CollisionEvent &event);
        void initialize(std::shared_ptr<BBOC::World> world) override;
        void updateState(double delta) override;
        #endif

    private:
        void snakeMovement(bool isHead, int trajectory);
    private:
        std::weak_ptr<BBOC::PhysicsComponent> _physics;
        double _delta{0.};
        double _bigDelta{0.};
        int _hp = 20;
        bool _stopped = false;
        bool _lastMovement = false;
    };
}
