#include "bboc/game/rtype/player/projectile/SpeedRounds.hpp"

#include "bboc/game/rtype/player/projectile/PowerUp.hpp"

#include "bboc/game/rtype/player/Player.hpp"

#include "bboc/game/rtype/Assets.hpp"

#include <bboc/engine/Engine.hpp>

#include "bboc/engine/subsystem/physics/PhysicsSubsystem.hpp"

namespace RType {
    SpeedRounds::SpeedRounds(BBOC::UID id, int xDirection, int yDirection) : BBOC::Actor(id) {
        this->setWorldPosition(BBOC::Vector2d(0., 100.));
        this->setScale(BBOC::Vector2d(1., 1.));
        this->setRotation(0.);
        this->addComponent<BBOC::PhysicsComponent>(BBOC::Vector2d(1. * xDirection, 100. * yDirection), 1, 0.0, true);

        this->setFollowCamera(true);

        setSprite(xDirection, yDirection);

        BBOC::Rectangle2d rectangle2 = BBOC::Rectangle2d(BBOC::Point2d(0., 0.), BBOC::Point2d(20., 20.));
        BBOC::Vector2d offset = BBOC::Vector2d(0., 0.);
        this->addComponent<BBOC::CollisionBoxComponent>(rectangle2, offset);

        this->addComponent<BBOC::SoundComponent>("SHOOT_SFX");
        #if defined(BBOC_SERVER)
        auto &physicsEventBus = BBOC::engine->getSubsystem<BBOC::PhysicsSubsystem>()->getEventBus();
        physicsEventBus.subscribe<BBOC::CollisionEvent>(this, &SpeedRounds::collisionEvent);
        #endif
    }

    SpeedRounds::~SpeedRounds() {
        #if defined(BBOC_SERVER)
        auto &physicsEventBus = BBOC::engine->getSubsystem<BBOC::PhysicsSubsystem>()->getEventBus();
        physicsEventBus.unsubscribe(this);
        #endif
    }

    void SpeedRounds::setSprite([[maybe_unused]] int xDirection, [[maybe_unused]] int yDirection) {
        std::vector<BBOC::Rectangle2d> rocketUp;
        std::vector<BBOC::Rectangle2d> rocketDown;
        std::vector<BBOC::Rectangle2d> upRocketToRoundRight;
        std::vector<BBOC::Rectangle2d> upRocketToRoundLeft;
        std::vector<BBOC::Rectangle2d> downRocketToRoundRight;
        std::vector<BBOC::Rectangle2d> downRocketToRoundLeft;
        std::vector<BBOC::Rectangle2d> roundRight;
        std::vector<BBOC::Rectangle2d> roundLeft;

        // spritesheet :
        //  0  1  2  3  4  5  6  7
        //  8  9  10 11 12 13 14 15
        // rocket up : 0 1 looping
        // rocket down : 6 7 looping
        // top rocket to round right : 2 linked to round right
        // top rocket to round left : 5 linked to round left
        // bottom rocket to round right : 3 linked to round right
        // bottom rocket to round left : 4 linked to round left
        // round right : 8 9 10 11 looping
        // round left : 12 13 14 15 looping
        // all sprites are 20 * 20

        std::vector<std::vector<BBOC::Rectangle2d>> animations;
        BBOC::Point2d size(20., 20.);

        // Rocket up
        BBOC::Point2d position(0., 0.);
        for (int i = 0; i < 2; i++) {
            rocketUp.push_back(BBOC::Rectangle2d(position, size));
            position.x() += 20.;
        }
        animations.push_back(rocketUp);

        // Rocket down
        position = BBOC::Point2d(120., 0.);
        for (int i = 0; i < 2; i++) {
            rocketDown.push_back(BBOC::Rectangle2d(position, size));
            position.x() += 20.;
        }
        animations.push_back(rocketDown);

        // Top rocket to round right
        position = BBOC::Point2d(40., 0.);
        for (int i = 0; i < 1; i++) {
            upRocketToRoundRight.push_back(BBOC::Rectangle2d(position, size));
            position.x() += 20.;
        }
        animations.push_back(upRocketToRoundRight);

        // Top rocket to round left
        position = BBOC::Point2d(100., 0.);
        for (int i = 0; i < 1; i++) {
            upRocketToRoundLeft.push_back(BBOC::Rectangle2d(position, size));
            position.x() += 20.;
        }
        animations.push_back(upRocketToRoundLeft);

        // Bottom rocket to round right
        position = BBOC::Point2d(60., 0.);
        for (int i = 0; i < 1; i++) {
            downRocketToRoundRight.push_back(BBOC::Rectangle2d(position, size));
            position.x() += 20.;
        }
        animations.push_back(downRocketToRoundRight);

        // Bottom rocket to round left
        position = BBOC::Point2d(80., 0.);
        for (int i = 0; i < 1; i++) {
            downRocketToRoundLeft.push_back(BBOC::Rectangle2d(position, size));
            position.x() += 20.;
        }
        animations.push_back(downRocketToRoundLeft);

        // Round right
        position = BBOC::Point2d(0., 20.);
        for (int i = 0; i < 4; i++) {
            roundRight.push_back(BBOC::Rectangle2d(position, size));
            position.x() += 20.;
        }
        animations.push_back(roundRight);

        // Round left
        position = BBOC::Point2d(80., 20.);
        for (int i = 0; i < 4; i++) {
            roundLeft.push_back(BBOC::Rectangle2d(position, size));
            position.x() += 20.;
        }
        animations.push_back(roundLeft);

        _SpeedRounds = this->addComponent<BBOC::AnimatedDrawableComponent>(200.0, animations, "SPEED_ROUNDS_BULLET_SPRITESHEET", true);

        auto animationPtr = _SpeedRounds.lock();
        if (animationPtr) {
            animationPtr->setAnimationLoop(0, true);
            animationPtr->setAnimationLoop(1, true);
            animationPtr->setAnimationLoop(2, false, 6);
            animationPtr->setAnimationLoop(3, false, 7);
            animationPtr->setAnimationLoop(4, false, 6);
            animationPtr->setAnimationLoop(5, false, 7);
            animationPtr->setAnimationLoop(6, true);
            animationPtr->setAnimationLoop(7, true);

            if (yDirection > 0 && xDirection > 0)
                animationPtr->setState(0);
            if (yDirection < 0 && xDirection > 0)
                animationPtr->setState(1);
            if (yDirection > 0 && xDirection < 0)
                animationPtr->setState(1);
            if (yDirection < 0 && xDirection < 0)
                animationPtr->setState(0);
        }
    }

    #if defined(BBOC_SERVER)
    void SpeedRounds::collisionEvent(const BBOC::CollisionEvent &event) {
        std::shared_ptr<BBOC::Actor> actor1 = event.actor1;
        std::shared_ptr<BBOC::Actor> actor2 = event.actor2;

        if (actor2.get() == this && (std::dynamic_pointer_cast<PowerUp>(actor1) == 0 &&
            std::dynamic_pointer_cast<SpeedRounds>(actor1) == 0 &&
            std::dynamic_pointer_cast<Player>(actor1) == 0)) {
            auto animationPtr = _SpeedRounds.lock();
            auto physicsPtr = this->getComponent<BBOC::PhysicsComponent>();
            if (physicsPtr) {
                BBOC::Vector2d velocity = physicsPtr->getVelocity();
                velocity.y() = 0.;
                if (velocity.x() > 0)
                    velocity.x() = 100.;
                else
                    velocity.x() = -100.;
                physicsPtr->setVelocity(velocity);
                if (animationPtr) {
                    if (animationPtr->getAnimationState() == 6 || animationPtr->getAnimationState() == 7)
                        BBOC::engine->getGame()->getActiveWorld().lock()->deleteActor(this->getUID());
                    if (velocity.x() > 0)
                        animationPtr->setState(6);
                    else
                        animationPtr->setState(7);
                }
            }
        }
    }

    void SpeedRounds::updateState([[maybe_unused]] double delta) {
        BBOC::Camera &camera = BBOC::engine->getGame()->getActiveWorld().lock()->getCamera();

        BBOC::Vector2d position = this->getCameraPosition(camera);
        if (position.x() > camera.getSize().x() || position.x() < 0 || position.y() > camera.getSize().y() || position.y() < 0) {
            BBOC::engine->getGame()->getActiveWorld().lock()->deleteActor(this->getUID());
        }
    }
    #endif
}
