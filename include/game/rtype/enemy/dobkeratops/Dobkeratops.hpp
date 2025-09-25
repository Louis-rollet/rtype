#include <bboc/engine/actor/Actor.hpp>

#include <bboc/engine/component/Component.hpp>

#include <bboc/engine/subsystem/interface/component/AnimatedDrawableComponent.hpp>

#include <bboc/engine/subsystem/physics/component/PhysicsComponent.hpp>
#include <bboc/engine/subsystem/physics/component/CollisionBoxComponent.hpp>

#include "bboc/engine/subsystem/physics/event/CollisionEvent.hpp"
#include "bboc/engine/game/event/ActorAddedEvent.hpp"

#include <bboc/engine/subsystem/interface/component/MusicComponent.hpp>

#include "bboc/game/rtype/enemy/dobkeratops/DobkeTail.hpp"

namespace RType {
    class Dobkeratops : public BBOC::Actor {
    public:
        Dobkeratops(BBOC::UID id = 0);

        ~Dobkeratops() override;

        #if defined(BBOC_SERVER)
        void collisionEvent(const BBOC::CollisionEvent &event);
        void initialize(std::shared_ptr<BBOC::World> world) override;
        void updateState(double delta) override;
        #endif

    private:
        std::weak_ptr<BBOC::CollisionBoxComponent> _collisionBoxHead;
        std::weak_ptr<BBOC::CollisionBoxComponent> _collisionBoxBack;
        std::weak_ptr<BBOC::CollisionBoxComponent> _collisionBoxBottom;
        std::weak_ptr<BBOC::CollisionBoxComponent> _collisionBoxMain;
        std::shared_ptr<BBOC::AnimatedDrawableComponent> _animationHead;
        BBOC::Vector2d _origin;
        std::vector<std::weak_ptr<DobkeTail>> _tails;
        std::weak_ptr<BBOC::PhysicsComponent> _physics;
        double _delta{0.};
        int _hp = 10;
        int fired = 0;
    };
}
