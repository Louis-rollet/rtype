#include "bboc/game/rtype/enemy/dobkeratops/DobkeTail.hpp"

#include "bboc/game/rtype/enemy/dobkeratops/Dobkeratops.hpp"

#include "bboc/game/rtype/player/Player.hpp"
#include "bboc/game/rtype/player/projectile/Bullet.hpp"
#include "bboc/game/rtype/RType.hpp"


#include "bboc/game/rtype/Assets.hpp"

#include <bboc/engine/Engine.hpp>
#include <bboc/engine/subsystem/physics/PhysicsSubsystem.hpp>

namespace RType {
    DobkeTail::DobkeTail(BBOC::UID id, BBOC::Rectangle2d rectangle) :
        BBOC::Actor(id),
        _physics(this->addComponent<BBOC::PhysicsComponent>(BBOC::Vector2d(0., 0.), 1, 0.0, false)) {
        std::vector<BBOC::Rectangle2d> frames;
        std::vector<std::vector<BBOC::Rectangle2d>> animations;
        frames.push_back(rectangle);
        animations.push_back(frames);
        
        this->addComponent<BBOC::AnimatedDrawableComponent>(200.0, animations, "DOBKERATOPS_SPRITESHEET", true);
        this->setWorldPosition(BBOC::Vector2d(0., 100.));
        this->setScale(BBOC::Vector2d(1.0, 1.0));
        this->setRotation(0.);
        this->setFollowCamera(false);

        BBOC::Rectangle2d rectangle2 = BBOC::Rectangle2d(BBOC::Point2d(0., 0.), BBOC::Point2d(rectangle.width(), rectangle.height()));
        BBOC::Vector2d offset = BBOC::Vector2d(0., 0.);
        this->addComponent<BBOC::CollisionBoxComponent>(rectangle2, offset);
    }

    DobkeTail::~DobkeTail() {
        #if defined(BBOC_SERVER)
        if (auto physicsSubsystem = BBOC::engine->getSubsystem<BBOC::PhysicsSubsystem>()) {
        physicsSubsystem->getEventBus().unsubscribe(this);
        }
        #endif
    }

    #if defined(BBOC_SERVER)
    void DobkeTail::initialize([[maybe_unused]] std::shared_ptr<BBOC::World> world) {
        BBOC::engine->getSubsystem<BBOC::PhysicsSubsystem>()->getEventBus().subscribe<BBOC::CollisionEvent>(this, &DobkeTail::collisionEvent);
    }
    
    void DobkeTail::collisionEvent([[maybe_unused]] const BBOC::CollisionEvent &event) {
        std::shared_ptr<BBOC::Actor> actor1 = event.actor1;
        std::shared_ptr<BBOC::Actor> actor2 = event.actor2;

        if (actor2.get() == this &&
            std::dynamic_pointer_cast<Player>(actor1) != 0 &&
            std::dynamic_pointer_cast<Bullet>(actor1) != 0) {
            BBOC::engine->getGame()->getActiveWorld().lock()->deleteActor(actor2->getUID());
        }
    }

    void DobkeTail::updateState([[maybe_unused]] double delta) {
        _delta += delta;

        if (_delta > 500.){
            _delta = 0.;
        }
    }
    #endif
}
