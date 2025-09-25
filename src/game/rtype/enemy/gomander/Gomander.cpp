#include "bboc/game/rtype/enemy/gomander/Gomander.hpp"

#include <bboc/engine/subsystem/network/NetworkSubsystem.hpp>
#include <bboc/engine/subsystem/physics/PhysicsSubsystem.hpp>

#include "bboc/game/rtype/player/Player.hpp"
#include "bboc/game/rtype/player/projectile/Bullet.hpp"
#include "bboc/game/rtype/player/projectile/DualLasers.hpp"
#include "bboc/game/rtype/player/projectile/BouncingLasers.hpp"
#include "bboc/game/rtype/player/projectile/SpeedRounds.hpp"

#include "bboc/game/rtype/enemy/gomander/GomanderBodyPart.hpp"

#include "bboc/game/rtype/particle/Explosion.hpp"

#include "bboc/game/rtype/event/ChangeWorldEvent.hpp"

#include <bboc/engine/Engine.hpp>

#include <spdlog/spdlog.h>

namespace RType {
    Gomander::Gomander(BBOC::UID id) :
        BBOC::Actor(id)
    {
        this->setSprite();
        #if defined(BBOC_SERVER)
        this->setFollowCamera(true);
        this->_stopped = false;
        _physics = this->addComponent<BBOC::PhysicsComponent>(BBOC::Vector2d(-20., 0.), 1, 0.0, false);
        BBOC::Point2d size(100., 100.);
        BBOC::Point2d position(0., 0.);
        BBOC::Vector2d offset(80., 20.);
        this->addComponent<BBOC::CollisionBoxComponent>(BBOC::Rectangle2d(position, size), offset);
        #endif
    }

    Gomander::~Gomander() {
        #if defined(BBOC_SERVER)
        if (auto physicsSubsystem = BBOC::engine->getSubsystem<BBOC::PhysicsSubsystem>()) {
            physicsSubsystem->getEventBus().unsubscribe(this);
            auto world = BBOC::engine->getGame()->getActiveWorld().lock();
            if (world) {
                world->addActor<Explosion>(0, 3, BBOC::Vector2d(this->getWorldPosition().x(), this->getWorldPosition().y()));
                world->addActor<Explosion>(0, 3, BBOC::Vector2d(this->getWorldPosition().x() + 72, this->getWorldPosition().y()));
                world->addActor<Explosion>(0, 3, BBOC::Vector2d(this->getWorldPosition().x() + 123, this->getWorldPosition().y()));
                world->addActor<Explosion>(0, 3, BBOC::Vector2d(this->getWorldPosition().x(), this->getWorldPosition().y() + 53));
                world->addActor<Explosion>(0, 3, BBOC::Vector2d(this->getWorldPosition().x() + 65, this->getWorldPosition().y() + 68));
                world->addActor<Explosion>(0, 3, BBOC::Vector2d(this->getWorldPosition().x() + 133, this->getWorldPosition().y() + 70));
                world->addActor<Explosion>(0, 3, BBOC::Vector2d(this->getWorldPosition().x(), this->getWorldPosition().y() + 118));
                world->addActor<Explosion>(0, 3, BBOC::Vector2d(this->getWorldPosition().x() + 66, this->getWorldPosition().y() + 129));
                world->addActor<Explosion>(0, 3, BBOC::Vector2d(this->getWorldPosition().x() + 142, this->getWorldPosition().y() + 128));
            }
            BBOC::engine->getEventBus().emit<ChangeWorldEvent>(2);

        }
        #endif
    }

    void Gomander::setSprite() {
        std::vector<BBOC::Rectangle2d> gomander;

        std::vector<std::vector<BBOC::Rectangle2d>> animations;
        BBOC::Point2d size(260., 143.);
        BBOC::Point2d position(260., 0.);
        gomander.push_back(BBOC::Rectangle2d(position, size));
        position.x() = 0.;
        gomander.push_back(BBOC::Rectangle2d(position, size));
        position.x() = 260.;
        position.y() = 143.;
        gomander.push_back(BBOC::Rectangle2d(position, size));
        position.x() = 0.;
        gomander.push_back(BBOC::Rectangle2d(position, size));
        position.x() = 260.;
        position.y() = 286.;
        gomander.push_back(BBOC::Rectangle2d(position, size));
        position.x() = 0.;
        gomander.push_back(BBOC::Rectangle2d(position, size));
        position.x() = 260.;
        position.y() = 429.;
        gomander.push_back(BBOC::Rectangle2d(position, size));
        position.x() = 0.;
        gomander.push_back(BBOC::Rectangle2d(position, size));
        // reverse animation
        position.x() = 0.;
        gomander.push_back(BBOC::Rectangle2d(position, size));
        position.x() = 0.;
        position.y() = 429.;
        gomander.push_back(BBOC::Rectangle2d(position, size));
        position.x() = 0.;
        gomander.push_back(BBOC::Rectangle2d(position, size));
        position.x() = 0.;
        position.y() = 286.;
        gomander.push_back(BBOC::Rectangle2d(position, size));
        position.x() = 260.;
        gomander.push_back(BBOC::Rectangle2d(position, size));
        position.x() = 0.;
        position.y() = 143.;
        gomander.push_back(BBOC::Rectangle2d(position, size));
        position.x() = 260.;
        gomander.push_back(BBOC::Rectangle2d(position, size));
        position.x() = 0.;
        gomander.push_back(BBOC::Rectangle2d(position, size));
        position.x() = 260.;
        gomander.push_back(BBOC::Rectangle2d(position, size));

        animations.push_back(gomander);

        this->addComponent<BBOC::AnimatedDrawableComponent>(200.0, animations, "GOMANDER", true);
    }

    void Gomander::takeDamage(int damage) {
        _hp -= damage;
        if (_hp <= 0) {
            BBOC::engine->getGame()->getActiveWorld().lock()->deleteActor(this->getUID());
        }
    }

    void Gomander::snakeMovement(bool isHead, int trajectory) {
        auto world = BBOC::engine->getGame()->getActiveWorld().lock();
        auto actorPtr = world->getActor(this->getUID()).lock();
        auto gomanderPtr = std::dynamic_pointer_cast<Gomander>(actorPtr);
        if (!gomanderPtr) return;

        std::shared_ptr<GomanderBodyPart> gomanderBodyPart = std::make_shared<GomanderBodyPart>(0, trajectory, isHead);
        gomanderBodyPart->setGomander(gomanderPtr);
        if (trajectory == 1)
            gomanderBodyPart->setWorldPosition(this->getWorldPosition() + BBOC::Vector2d(160., -10.));
        if (trajectory == 0)
            gomanderBodyPart->setWorldPosition(this->getWorldPosition() + BBOC::Vector2d(60., 10.));
        BBOC::engine->getGame()->getActiveWorld().lock()->addActor<GomanderBodyPart>(std::move(gomanderBodyPart));
    }

    #if defined(BBOC_SERVER)
    void Gomander::initialize([[maybe_unused]] std::shared_ptr<BBOC::World> world) {
        BBOC::engine->getSubsystem<BBOC::PhysicsSubsystem>()->getEventBus().subscribe<BBOC::CollisionEvent>(this, &Gomander::collisionEvent);
    }

    void Gomander::collisionEvent([[maybe_unused]] const BBOC::CollisionEvent &event) {
        // the body is not supposed to take damage

        // std::shared_ptr<BBOC::Actor> actor1 = event.actor1;
        // std::shared_ptr<BBOC::Actor> actor2 = event.actor2;

        // if (actor2.get() == this &&
        // (std::dynamic_pointer_cast<Player>(actor1) != 0 ||
        //  std::dynamic_pointer_cast<Bullet>(actor1) != 0 ||
        //  std::dynamic_pointer_cast<DualLasers>(actor1) != 0 ||
        //  std::dynamic_pointer_cast<BouncingLasers>(actor1) != 0 ||
        //  std::dynamic_pointer_cast<SpeedRounds>(actor1) != 0)) {
        //     _hp--;
        //     if (_hp <= 0) {
        //         BBOC::engine->getGame()->getActiveWorld().lock()->deleteActor(this->getUID());
        //     }
        // }
    }
    #endif

    #if defined(BBOC_SERVER)
    void Gomander::updateState(double delta) {
        if (!_stopped) {
            BBOC::Camera &camera = BBOC::engine->getGame()->getActiveWorld().lock()->getCamera();
            BBOC::Vector2d position = this->getCameraPosition(camera);
            if (position.x() < camera.getSize().x() / 2 - 100) {
                this->_stopped = true;
                this->_physics.lock()->setVelocity(BBOC::Vector2d(0., 0.));
            }
        }

        if (_stopped) {
            this->_delta += delta;
            if (this->_delta >= 0.2) {
                this->_delta = 0.;
                this->_bigDelta += 0.2;
            }
            if (this->_bigDelta >= 2.) {
                if (this->_bigDelta >= 2. && this->_bigDelta < 2.2) {
                    this->snakeMovement(true, _lastMovement ? 1 : 0);
                }
                for (double delta = 6.0; delta <= 60.0; delta += 4.0) {
                    if (this->_bigDelta >= delta && this->_bigDelta < delta + 0.2) {
                        this->snakeMovement(false, _lastMovement ? 1 : 0);
                    }
                }
            }
            if (this->_bigDelta >= 200.) {
                this->_bigDelta = 0.;
                this->_lastMovement = !this->_lastMovement;
            }
        }
    }
    #endif
}