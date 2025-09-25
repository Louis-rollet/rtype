#include "bboc/game/rtype/player/projectile/BouncingLasers.hpp"

#include "bboc/game/rtype/player/projectile/PowerUp.hpp"

#include "bboc/game/rtype/player/Player.hpp"

#include "bboc/game/rtype/Assets.hpp"

#include <bboc/engine/Engine.hpp>

#include "bboc/engine/subsystem/physics/PhysicsSubsystem.hpp"

namespace RType {
    BouncingLasers::BouncingLasers(BBOC::UID id, int xDirection, int yDirection) : BBOC::Actor(id) {
        this->setWorldPosition(BBOC::Vector2d(0., 100.));
        this->setScale(BBOC::Vector2d(0.5, 0.5));
        this->setRotation(0.);
        this->addComponent<BBOC::PhysicsComponent>(BBOC::Vector2d(100. * xDirection, 200. * yDirection), 1, 0.0, true);

        this->setFollowCamera(true);

        setSprite(xDirection, yDirection);

        BBOC::Rectangle2d rectangle2 = BBOC::Rectangle2d(BBOC::Point2d(0., 0.), BBOC::Point2d(20., 20.));
        BBOC::Vector2d offset = BBOC::Vector2d(0., 0.);
        this->addComponent<BBOC::CollisionBoxComponent>(rectangle2, offset);

        this->addComponent<BBOC::SoundComponent>("SHOOT_SFX");
        #if defined(BBOC_SERVER)
        auto &physicsEventBus = BBOC::engine->getSubsystem<BBOC::PhysicsSubsystem>()->getEventBus();
        physicsEventBus.subscribe<BBOC::CollisionEvent>(this, &BouncingLasers::collisionEvent);
        #endif
    }

    BouncingLasers::~BouncingLasers() {
        #if defined(BBOC_SERVER)
        auto &physicsEventBus = BBOC::engine->getSubsystem<BBOC::PhysicsSubsystem>()->getEventBus();
        physicsEventBus.unsubscribe(this);
        #endif
    }

    void BouncingLasers::setSprite([[maybe_unused]] int xDirection,[[maybe_unused]] int yDirection) {
        std::vector<BBOC::Rectangle2d> bulletTopRight;
        std::vector<BBOC::Rectangle2d> bulletBottomRight;
        std::vector<BBOC::Rectangle2d> bulletStraight;
        std::vector<BBOC::Rectangle2d> bulletBoum;

        std::vector<std::vector<BBOC::Rectangle2d>> animations;
        BBOC::Point2d size(20., 20.);

        BBOC::Point2d position(0., 0.);
        bulletStraight.push_back(BBOC::Rectangle2d(position, size));
        animations.push_back(bulletStraight);

        position.x() = 8 * 20;
        bulletTopRight.push_back(BBOC::Rectangle2d(position, size));
        animations.push_back(bulletTopRight);

        position.x() = 11 * 20;
        bulletBottomRight.push_back(BBOC::Rectangle2d(position, size));
        animations.push_back(bulletBottomRight);

        position.x() = 0;
        position.y() = 20;
        for (int i = 0; i < 4; i++) {
            bulletBoum.push_back(BBOC::Rectangle2d(position, size));
            position.x() += 20;
        }
        animations.push_back(bulletBoum);

        _BouncingLasers = this->addComponent<BBOC::AnimatedDrawableComponent>(20.0, animations, "BOUNCING_LASERS_BULLET_SPRITESHEET", true);
        auto animationPtr = _BouncingLasers.lock();
        if (animationPtr)
            animationPtr->setAnimationLoop(3, false);
    }

    #if defined(BBOC_SERVER)
    void BouncingLasers::collisionEvent(const BBOC::CollisionEvent &event) {
        std::shared_ptr<BBOC::Actor> actor1 = event.actor1;
        std::shared_ptr<BBOC::Actor> actor2 = event.actor2;

        if (actor2.get() == this && std::dynamic_pointer_cast<BouncingLasers>(actor1) == 0){
            if (std::dynamic_pointer_cast<PowerUp>(actor1) == 0 &&
            std::dynamic_pointer_cast<BouncingLasers>(actor1) == 0 &&
            std::dynamic_pointer_cast<Player>(actor1) == 0) {
                auto animationPtr = _BouncingLasers.lock();
                if (animationPtr)
                    animationPtr->setState(3);
                BBOC::engine->getGame()->getActiveWorld().lock()->deleteActor(actor2->getUID());
            }
        }
    }

    void BouncingLasers::updateState([[maybe_unused]] double delta) {
        BBOC::Camera &camera = BBOC::engine->getGame()->getActiveWorld().lock()->getCamera();

        BBOC::Vector2d position = this->getCameraPosition(camera);
        if (position.x() > camera.getSize().x() || position.x() < 0) {
            BBOC::engine->getGame()->getActiveWorld().lock()->deleteActor(this->getUID());
        }
        if (position.y() > camera.getSize().y() || position.y() < 0) {
            auto physicsPtr = this->getComponent<BBOC::PhysicsComponent>();
            if (physicsPtr) {
                BBOC::Vector2d velocity = physicsPtr->getVelocity();
                velocity.y() = -velocity.y();
                physicsPtr->setVelocity(velocity);
                auto animationPtr = _BouncingLasers.lock();
                if (animationPtr) {
                    if (velocity.y() > 0 && velocity.x() > 0) {
                        animationPtr->setState(1);
                    } else if (velocity.y() < 0 && velocity.x() > 0) {
                        animationPtr->setState(2);
                    } else if (velocity.y() > 0 && velocity.x() < 0) {
                        animationPtr->setState(2);
                    } else if (velocity.y() < 0 && velocity.x() < 0) {
                        animationPtr->setState(1);
                    } else {
                        animationPtr->setState(0);
                    }
                }
            }
        }
    }
    #endif
}
