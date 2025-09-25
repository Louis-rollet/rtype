#include "bboc/game/rtype/enemy/gomander/GomanderBodyPart.hpp"

#include <bboc/engine/subsystem/network/NetworkSubsystem.hpp>
#include <bboc/engine/subsystem/physics/PhysicsSubsystem.hpp>

#include "bboc/game/rtype/player/Player.hpp"
#include "bboc/game/rtype/player/projectile/Bullet.hpp"
#include "bboc/game/rtype/player/projectile/DualLasers.hpp"
#include "bboc/game/rtype/player/projectile/BouncingLasers.hpp"
#include "bboc/game/rtype/player/projectile/SpeedRounds.hpp"

#include "bboc/game/rtype/enemy/gomander/Gomander.hpp"

#include "bboc/game/rtype/particle/Explosion.hpp"

#include <bboc/engine/Engine.hpp>

#include <spdlog/spdlog.h>

namespace RType {
    GomanderBodyPart::~GomanderBodyPart() {
        #if defined(BBOC_SERVER)
        if (auto physicsSubsystem = BBOC::engine->getSubsystem<BBOC::PhysicsSubsystem>()) {
            physicsSubsystem->getEventBus().unsubscribe(this);
            // auto world = BBOC::engine->getGame()->getActiveWorld().lock();
            // if (world) {
            //     world->addActor<Explosion>(0, 2, BBOC::Vector2d(this->getWorldPosition().x(), this->getWorldPosition().y()));
            // }
        }
        auto &physicsEventBus = BBOC::engine->getSubsystem<BBOC::PhysicsSubsystem>()->getEventBus();
        physicsEventBus.unsubscribe(this);
        #endif
    }

    void GomanderBodyPart::setSprite() {
        std::vector<BBOC::Rectangle2d> gomanderHead;
        std::vector<BBOC::Rectangle2d> gomanderBody;
        std::vector<BBOC::Rectangle2d> gomanderWeakPoint;

        std::vector<std::vector<BBOC::Rectangle2d>> animations;
        BBOC::Point2d size(34., 34.);
        BBOC::Point2d position(0., 0.);
        gomanderHead.push_back(BBOC::Rectangle2d(position, size));
        animations.push_back(gomanderHead);
        position.x() = 34;
        gomanderBody.push_back(BBOC::Rectangle2d(position, size));
        animations.push_back(gomanderBody);
        position.x() = 68;
        gomanderWeakPoint.push_back(BBOC::Rectangle2d(position, size));
        animations.push_back(gomanderWeakPoint);
        _drawable = this->addComponent<BBOC::AnimatedDrawableComponent>(200.0, animations, "GOMANDER_SNAKE", true);

        auto drawablePtr = _drawable.lock();
        if (drawablePtr) {
            drawablePtr->setOrigin(BBOC::Vector2d(17., 17.));
            if (_isHead)
                drawablePtr->setState(0);
            else
                drawablePtr->setState(2);
        }
    }

    void GomanderBodyPart::setTrajectory(int direction) {
        auto physics = _physics.lock();
        if (physics) {
            double speed = 50.;
            switch (direction) {
                case 0:
                    physics->setVelocity(BBOC::Vector2d(0., -speed));
                    break;
                case 1:
                    physics->setVelocity(BBOC::Vector2d(speed, -speed));
                    break;
                case 2:
                    physics->setVelocity(BBOC::Vector2d(speed, 0.));
                    break;
                case 3:
                    physics->setVelocity(BBOC::Vector2d(speed, speed));
                    break;
                case 4:
                    physics->setVelocity(BBOC::Vector2d(0., speed));
                    break;
                case 5:
                    physics->setVelocity(BBOC::Vector2d(-speed, speed));
                    break;
                case 6:
                    physics->setVelocity(BBOC::Vector2d(-speed, 0.));
                    break;
                case 7:
                    physics->setVelocity(BBOC::Vector2d(-speed, -speed));
                    break;
                default:
                    break;
            }
        }
    }

    #if defined(BBOC_SERVER)
    void GomanderBodyPart::initialize([[maybe_unused]] std::shared_ptr<BBOC::World> world) {
        BBOC::engine->getSubsystem<BBOC::PhysicsSubsystem>()->getEventBus().subscribe<BBOC::CollisionEvent>(this, &GomanderBodyPart::collisionEvent);
    }

    void GomanderBodyPart::collisionEvent(const BBOC::CollisionEvent &event) {
        std::shared_ptr<BBOC::Actor> actor1 = event.actor1;
        std::shared_ptr<BBOC::Actor> actor2 = event.actor2;

        if (this->_isHit)
            return;
        if (actor2.get() == this &&
        (std::dynamic_pointer_cast<Player>(actor1) != 0 ||
         std::dynamic_pointer_cast<Bullet>(actor1) != 0 ||
         std::dynamic_pointer_cast<DualLasers>(actor1) != 0 ||
         std::dynamic_pointer_cast<BouncingLasers>(actor1) != 0 ||
         std::dynamic_pointer_cast<SpeedRounds>(actor1) != 0)) {
            if (_isHead) {
                auto gomanderPtr = _gomander.lock();
                if (gomanderPtr) {
                    gomanderPtr->takeDamage(2);
                }
            } else {
                auto drawablePtr = _drawable.lock();
                if (drawablePtr) {
                    drawablePtr->setState(1);
                }
                auto gomanderPtr = _gomander.lock();
                if (gomanderPtr) {
                    gomanderPtr->takeDamage(1);
                }
            }
            this->_isHit = true;
        }
    }
    #endif

    #if defined(BBOC_SERVER)
    void GomanderBodyPart::updateState(double delta) {
        this->_delta += delta;
        if (this->_delta >= 0.2) {
            this->_delta = 0.;
            this->_bigDelta += 0.2;
        }

        // 0 = up, 1 = up right, 2 = right, 3 = down right, 4 = down, 5 = down left, 6 = left, 7 = up left
        // mirrors for each are : 0 = 0, 1 = 7, 2 = 6, 3 = 5, 4 = 4, 5 = 3, 6 = 2, 7 = 1
        if (_trajectory == 1) {
            if (this->_bigDelta < 2.0) {
                setTrajectory(1);
            } else if (this->_bigDelta < 4.0) {
                setTrajectory(0);
            } else if (this->_bigDelta < 16.0) {
                setTrajectory(1);
            } else if (this->_bigDelta < 28.0) {
                setTrajectory(0);
            } else if (this->_bigDelta < 32.0) {
                setTrajectory(7);
            } else if (this->_bigDelta < 42.0) {
                setTrajectory(6);
            } else if (this->_bigDelta < 54.0) {
                setTrajectory(5);
            } else if (this->_bigDelta < 66.0) {
                setTrajectory(6);
            } else if (this->_bigDelta < 78.0) {
                setTrajectory(7);
            } else if (this->_bigDelta < 90.0) {
                setTrajectory(6);
            } else if (this->_bigDelta < 102.0) {
                setTrajectory(5);
            } else if (this->_bigDelta < 110.0) {
                setTrajectory(4);
            } else if (this->_bigDelta < 126.0) {
                setTrajectory(3);
            }
        }

        if (_trajectory == 0) {
            if (this->_bigDelta < 2.0) {
                setTrajectory(7);
            } else if (this->_bigDelta < 4.0) {
                setTrajectory(0);
            } else if (this->_bigDelta < 16.0) {
                setTrajectory(7);
            } else if (this->_bigDelta < 28.0) {
                setTrajectory(0);
            } else if (this->_bigDelta < 32.0) {
                setTrajectory(1);
            } else if (this->_bigDelta < 42.0) {
                setTrajectory(2);
            } else if (this->_bigDelta < 54.0) {
                setTrajectory(3);
            } else if (this->_bigDelta < 66.0) {
                setTrajectory(2);
            } else if (this->_bigDelta < 78.0) {
                setTrajectory(1);
            } else if (this->_bigDelta < 90.0) {
                setTrajectory(2);
            } else if (this->_bigDelta < 110.0) {
                setTrajectory(3);
            } else if (this->_bigDelta < 116.0) {
                setTrajectory(4);
            } else if (this->_bigDelta < 128.0) {
                setTrajectory(5);
            }
        }

        if (this->_bigDelta >= 140.) {
            BBOC::engine->getGame()->getActiveWorld().lock()->deleteActor(this->getUID());
        }
    }
    #endif
}