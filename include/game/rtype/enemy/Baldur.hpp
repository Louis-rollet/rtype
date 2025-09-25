#include <bboc/engine/actor/Actor.hpp>

#include <bboc/engine/component/Component.hpp>

#include <bboc/engine/subsystem/interface/component/AnimatedDrawableComponent.hpp>

#include <bboc/engine/subsystem/physics/component/PhysicsComponent.hpp>
#include <bboc/engine/subsystem/physics/component/CollisionBoxComponent.hpp>

#include "bboc/engine/subsystem/physics/event/CollisionEvent.hpp"

#include <bboc/engine/subsystem/interface/component/MusicComponent.hpp>

namespace RType {
    class Baldur : public BBOC::Actor {
    public:
        Baldur(BBOC::UID id = 0, bool isreversed = false);
        ~Baldur() override;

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
        int _live{15};
        bool _isDead{false};
        bool _isOpened{false};
        bool _isReversed{false};
        bool _hasSpawned{false};
        size_t _hasSpawningNb = 0;
    };
}
