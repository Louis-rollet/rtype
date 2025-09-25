#include <bboc/engine/actor/Actor.hpp>

#include <bboc/engine/component/Component.hpp>

#include <bboc/engine/subsystem/interface/component/AnimatedDrawableComponent.hpp>

#include <bboc/engine/subsystem/physics/component/PhysicsComponent.hpp>
#include <bboc/engine/subsystem/physics/component/CollisionBoxComponent.hpp>

#include "bboc/engine/subsystem/physics/event/CollisionEvent.hpp"

#include <bboc/engine/subsystem/interface/component/MusicComponent.hpp>

namespace RType {
    class Zoydo : public BBOC::Actor {
    public:
        Zoydo(BBOC::UID id = 0);
        ~Zoydo() override;

        void setVelocity(const BBOC::Vector2d &velocity);

        BBOC::Vector2d getVelocity() const;

        #if defined(BBOC_SERVER)
        void initialize(std::shared_ptr<BBOC::World> world) override;
        void collisionEvent(const BBOC::CollisionEvent &event);
        void updateState(double delta) override;
        #endif

    private:
        std::weak_ptr<BBOC::PhysicsComponent> _physics;
        BBOC::Vector2d _origin;
        double _delta{0.};
        int _live{3};
        bool _isDead{false};
        bool _hasSpawned{false};
        bool _isMoving{false};
        bool _isHited{false};
        bool _hasHatched{false};
    };
}
