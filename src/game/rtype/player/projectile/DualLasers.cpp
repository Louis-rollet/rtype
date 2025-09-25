#include "bboc/game/rtype/player/projectile/DualLasers.hpp"

#include "bboc/game/rtype/player/projectile/PowerUp.hpp"

#include "bboc/game/rtype/player/Player.hpp"

#include "bboc/game/rtype/Assets.hpp"

#include <bboc/engine/Engine.hpp>

#include "bboc/engine/subsystem/physics/PhysicsSubsystem.hpp"

namespace RType {
    DualLasers::DualLasers(BBOC::UID id, bool direction) : BBOC::Actor(id) {
        this->setWorldPosition(BBOC::Vector2d(0., 100.));
        this->setScale(BBOC::Vector2d(0.5, 0.5));
        this->setRotation(0.);
        if (direction)
            this->addComponent<BBOC::PhysicsComponent>(BBOC::Vector2d(100., 0.), 1, 0.0, true);
        else
            this->addComponent<BBOC::PhysicsComponent>(BBOC::Vector2d(-100., 0.), 1, 0.0, true);
        this->setFollowCamera(true);

        setSprite(direction);

        BBOC::Rectangle2d rectangle2 = BBOC::Rectangle2d(BBOC::Point2d(0., 0.), BBOC::Point2d(50., 32.));
        BBOC::Vector2d offset = BBOC::Vector2d(11., 16.);
        this->addComponent<BBOC::CollisionBoxComponent>(rectangle2, offset);

        this->addComponent<BBOC::SoundComponent>("SHOOT_SFX");
        #if defined(BBOC_SERVER)
        auto &physicsEventBus = BBOC::engine->getSubsystem<BBOC::PhysicsSubsystem>()->getEventBus();
        physicsEventBus.subscribe<BBOC::CollisionEvent>(this, &DualLasers::collisionEvent);
        #endif
    }

    DualLasers::~DualLasers() {
        #if defined(BBOC_SERVER)
        auto &physicsEventBus = BBOC::engine->getSubsystem<BBOC::PhysicsSubsystem>()->getEventBus();
        physicsEventBus.unsubscribe(this);
        #endif
    }

    void DualLasers::setSprite(bool direction) {
        std::vector<BBOC::Rectangle2d> animationLoopRight;
        std::vector<BBOC::Rectangle2d> animationStartRight;
        std::vector<BBOC::Rectangle2d> animationLoopLeft;
        std::vector<BBOC::Rectangle2d> animationStartLeft;
        std::vector<std::vector<BBOC::Rectangle2d>> animations;
        BBOC::Point2d size(72., 64.);

        if (direction) {
            // Loop right animations
            for (double y = 0.; y < 2.; y++) {
                for (double x = 0.; x < 4.; x++) {
                    BBOC::Point2d position(x * 72., y * 64.);
                    animationLoopRight.push_back(BBOC::Rectangle2d(position, size));
                }
            }
            // Start right animations
            for (double y = 2.; y < 6.; y++) {
                for (double x = 0.; x < 4.; x++) {
                    BBOC::Point2d position(x * 72., y * 64.);
                    animationStartRight.push_back(BBOC::Rectangle2d(position, size));
                }
            }
            animations.push_back(animationStartRight);
            animations.push_back(animationLoopRight);
        } else {
            // Loop left animations
            for (double y = 0.; y < 2.; y++) {
                for (double x = 4.; x < 8.; x++) {
                    BBOC::Point2d position(x * 72., y * 64.);
                    animationLoopLeft.push_back(BBOC::Rectangle2d(position, size));
                }
            }
            // Start left animations
            for (double y = 2.; y < 6.; y++) {
                for (double x = 4.; x < 8.; x++) {
                    BBOC::Point2d position(x * 72., y * 64.);
                    animationStartLeft.push_back(BBOC::Rectangle2d(position, size));
                }
            }
            animations.push_back(animationStartLeft);
            animations.push_back(animationLoopLeft);
        }

        _DualLasers = this->addComponent<BBOC::AnimatedDrawableComponent>(50.0, animations, "DUAL_LASERS_BULLET_SPRITESHEET", true);
        auto animationPtr = _DualLasers.lock();
        if (animationPtr)
            animationPtr->setAnimationLoop(0, false, 1);
    }

    #if defined(BBOC_SERVER)
    void DualLasers::collisionEvent(const BBOC::CollisionEvent &event) {
        std::shared_ptr<BBOC::Actor> actor1 = event.actor1;
        std::shared_ptr<BBOC::Actor> actor2 = event.actor2;

        // if (actor2.get() == this && std::dynamic_pointer_cast<DualLasers>(actor1) == 0){
        //     // ignore collision with the powerup
        //     if (std::dynamic_pointer_cast<PowerUp>(actor1) == 0 && std::dynamic_pointer_cast<DualLasers>(actor1) == 0 && std::dynamic_pointer_cast<Player>(actor1) == 0) {
        //         // BBOC::engine->getGame()->getActiveWorld().lock()->deleteActor(actor2->getUID());
        //     }
        // }
    }

    void DualLasers::updateState([[maybe_unused]] double delta) {
        BBOC::Camera &camera = BBOC::engine->getGame()->getActiveWorld().lock()->getCamera();

        BBOC::Vector2d position = this->getCameraPosition(camera);
        if (position.x() > camera.getSize().x() || position.x() < 0) {
            BBOC::engine->getGame()->getActiveWorld().lock()->deleteActor(this->getUID());
        }
    }
    #endif
}
