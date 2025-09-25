#include <bboc/engine/actor/Actor.hpp>

#include <bboc/engine/component/Component.hpp>

#include <bboc/engine/subsystem/interface/component/AnimatedDrawableComponent.hpp>

#include <bboc/engine/subsystem/physics/component/PhysicsComponent.hpp>
#include <bboc/engine/subsystem/physics/component/CollisionBoxComponent.hpp>
#include <bboc/engine/subsystem/physics/PhysicsSubsystem.hpp>

#include "bboc/engine/subsystem/physics/event/CollisionEvent.hpp"
#include "bboc/engine/game/event/ActorAddedEvent.hpp"

#include <bboc/engine/subsystem/interface/component/MusicComponent.hpp>


namespace RType {
    class Gomander;

    class GomanderBodyPart : public BBOC::Actor {
    public:
        GomanderBodyPart(BBOC::UID id = 0, int trajectory = 0, bool isHead = false) :
            BBOC::Actor(id),
            _trajectory(trajectory),
            _isHead(isHead)
        {
            this->setFollowCamera(true);
            this->setWorldPosition(BBOC::Vector2d(0., 0.));
            this->setSprite();
            this->setTrajectory(trajectory == 0 ? 7 : 1);
            #if defined(BBOC_SERVER)
            BBOC::Point2d size(34., 34.);
            BBOC::Point2d position(0., 0.);
            BBOC::Vector2d offset(0., 0.);
            this->addComponent<BBOC::CollisionBoxComponent>(BBOC::Rectangle2d(position, size), offset);
            _physics = this->addComponent<BBOC::PhysicsComponent>(BBOC::Vector2d(0., 0.), 1, 0.0, true);
            auto &physicsEventBus = BBOC::engine->getSubsystem<BBOC::PhysicsSubsystem>()->getEventBus();
            physicsEventBus.subscribe<BBOC::CollisionEvent>(this, &GomanderBodyPart::collisionEvent);
            #endif
        }

        ~GomanderBodyPart() override;

        void setSprite();
        void setGomander(std::weak_ptr<Gomander> gomander ) {
            if (gomander.expired())
                return;
            this->_gomander = gomander;
            auto gomanderPtr = gomander.lock();
        }

        // 0 = up, 1 = up right, 2 = right, 3 = down right, 4 = down, 5 = down left, 6 = left, 7 = up left
        void setTrajectory(int direction);

        #if defined(BBOC_SERVER)
        void collisionEvent(const BBOC::CollisionEvent &event);
        void initialize(std::shared_ptr<BBOC::World> world) override;
        void updateState(double delta) override;
        #endif

    private:
        std::weak_ptr<BBOC::AnimatedDrawableComponent> _drawable;
        std::weak_ptr<BBOC::PhysicsComponent> _physics;
        double _delta{0.};
        double _bigDelta{0.};
        int _trajectory;
        bool _isHead;
        // gomander main class :
        std::weak_ptr<Gomander> _gomander;
        bool _isHit = false;
    };
}
