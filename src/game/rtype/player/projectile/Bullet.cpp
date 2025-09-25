#include "bboc/game/rtype/player/projectile/Bullet.hpp"

#include "bboc/game/rtype/Assets.hpp"

#include <bboc/engine/Engine.hpp>

#include "bboc/engine/subsystem/physics/PhysicsSubsystem.hpp"

namespace RType {
    Bullet::Bullet(BBOC::UID id) : BBOC::Actor(id) {
        std::vector<BBOC::Rectangle2d> frames;
        std::vector<std::vector<BBOC::Rectangle2d>> animations;
        BBOC::Point2d position(246., 84.);
        BBOC::Point2d size(20., 17.);
        frames.push_back(BBOC::Rectangle2d(position, size));
        animations.push_back(frames);

#if defined(BBOC_SERVER)
        std::weak_ptr<BBOC::AnimatedDrawableComponent> comp = this->addComponent<BBOC::AnimatedDrawableComponent>
                (200.0, animations,"PLAYER_SPRITESHEET", true);
#endif
        this->setWorldPosition(BBOC::Vector2d(0., 100.));
        this->setScale(BBOC::Vector2d(0.5, 0.5));
        this->setRotation(0.);
        this->addComponent<BBOC::PhysicsComponent>(BBOC::Vector2d(150., 0.), 1, 0.0, true);
        this->setFollowCamera(true);

        BBOC::Rectangle2d rectangle2 = BBOC::Rectangle2d(BBOC::Point2d(0., 0.), BBOC::Point2d(20., 17.));
        BBOC::Vector2d offset = BBOC::Vector2d(0., 0.);
        this->addComponent<BBOC::CollisionBoxComponent>(rectangle2, offset);
        this->addComponent<BBOC::SoundComponent>("SHOOT_SFX").lock()->play();
        #if defined(BBOC_SERVER)
        auto &physicsEventBus = BBOC::engine->getSubsystem<BBOC::PhysicsSubsystem>()->getEventBus();
        physicsEventBus.subscribe<BBOC::CollisionEvent>(this, &Bullet::collisionEvent);
        #endif
    }

    Bullet::~Bullet() {
        #if defined(BBOC_SERVER)
        auto &physicsEventBus = BBOC::engine->getSubsystem<BBOC::PhysicsSubsystem>()->getEventBus();
        physicsEventBus.unsubscribe(this);
        #endif
    }

    #if defined(BBOC_SERVER)
    void Bullet::collisionEvent(const BBOC::CollisionEvent &event) {
        std::shared_ptr<BBOC::Actor> actor1 = event.actor1;
        std::shared_ptr<BBOC::Actor> actor2 = event.actor2;

        if (actor2.get() == this &&
        std::dynamic_pointer_cast<Bullet>(actor1) == 0){
            BBOC::engine->getGame()->getActiveWorld().lock()->deleteActor(actor2->getUID());
        }
    }

    void Bullet::updateState([[maybe_unused]] double delta) {
        BBOC::Camera &camera = BBOC::engine->getGame()->getActiveWorld().lock()->getCamera();

        BBOC::Vector2d position = this->getCameraPosition(camera);
        if (position.x() > camera.getSize().x()) {
            BBOC::engine->getGame()->getActiveWorld().lock()->deleteActor(this->getUID());
        }
    }
    #endif
}
