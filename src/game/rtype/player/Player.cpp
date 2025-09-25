#include "bboc/game/rtype/player/Player.hpp"

#include "bboc/game/rtype/player/Lives.hpp"

#include "bboc/game/rtype/Assets.hpp"

#include "bboc/game/rtype/player/projectile/Bullet.hpp"
#include "bboc/game/rtype/player/projectile/PowerUp.hpp"
#include "bboc/game/rtype/player/projectile/DualLasers.hpp"
#include "bboc/game/rtype/player/projectile/BouncingLasers.hpp"
#include "bboc/game/rtype/player/projectile/SpeedRounds.hpp"

#include "bboc/game/rtype/enemy/pata-pata/Pata-Pata.hpp"

#include <bboc/engine/subsystem/network/NetworkSubsystem.hpp>
#include <bboc/engine/subsystem/physics/PhysicsSubsystem.hpp>

#include <bboc/engine/Engine.hpp>

#include <spdlog/spdlog.h>

namespace RType {
    Player::Player(BBOC::UID id, BBOC::UID connectionId) :
        BBOC::Actor(id),
        _physics(this->addComponent<BBOC::PhysicsComponent>(BBOC::Vector2d(0., 0.), 1, 0.0, false)),
        _collisionBox(this->addComponent<BBOC::CollisionBoxComponent>(BBOC::Rectangle2d(BBOC::Point2d(0., 0.), BBOC::Point2d(33., 15.)), BBOC::Vector2d(0., 0.))) {
        this->_connectionId = connectionId;
        std::vector<BBOC::Rectangle2d> animationBasic;
        std::vector<BBOC::Rectangle2d> animationDeath;
        std::vector<std::vector<BBOC::Rectangle2d>> animations;
        BBOC::Point2d position(100., 0.);
        BBOC::Point2d size(33., 15.);
        BBOC::Point2d position2(68., 342.);
        BBOC::Point2d size2(34., 30.);
        for (int i = 0; i < 4; i++) {
            animationBasic.push_back(BBOC::Rectangle2d(position, size));
            position.x() += 33.;
        }
        for (int i = 0; i < 12; i++) {
            animationDeath.push_back(BBOC::Rectangle2d(position2, size2));
            position2.x() += 34.;
        }
        animations.push_back(animationBasic);
        animations.push_back(animationDeath);

        this->setFollowCamera(true);

        this->addComponent<BBOC::AnimatedDrawableComponent>(200.0, animations, "PLAYER_SPRITESHEET", true);
        this->addComponent<BBOC::TextComponent>("Player", "RETRO_FONT", 6, 0., -2.);
        this->setWorldPosition(BBOC::Vector2d(0., 100.));
        this->setScale(BBOC::Vector2d(1., 1.));
        this->setRotation(0.);
        #if defined(BBOC_SERVER)
        auto &physicsEventBus = BBOC::engine->getSubsystem<BBOC::PhysicsSubsystem>()->getEventBus();
        physicsEventBus.subscribe<BBOC::CollisionEvent>(this, &Player::collisionEvent);
        #endif
        BBOC::engine->getEventBus().subscribe<BBOC::InterfaceActionPressEvent>(this, &Player::keyPressedEvent);
        BBOC::engine->getEventBus().subscribe<BBOC::InterfaceActionReleaseEvent>(this, &Player::keyReleasedEvent);
    }

    Player::~Player() {
        #if defined(BBOC_SERVER)
        BBOC::engine->getSubsystem<BBOC::PhysicsSubsystem>()->getEventBus().unsubscribe(this);
        BBOC::engine->getSubsystem<BBOC::NetworkSubsystem>()->getEventBus().unsubscribe(this);
        #endif
        BBOC::engine->getEventBus().unsubscribe(this);
    }

    void Player::keyPressedEvent(const BBOC::InterfaceActionPressEvent &event) {
        if (this->_connectionId != event.connection.id)
            return;

        if (event.action == "move_up") {
            this->setVelocity(this->getVelocity() + BBOC::Vector2d(0., -100.));
        } else if (event.action == "move_right") {
            this->setVelocity(this->getVelocity() + BBOC::Vector2d(100., 0.));
        } else if (event.action == "move_down") {
            this->setVelocity(this->getVelocity() + BBOC::Vector2d(0., 100.));
        } else if (event.action == "move_left") {
            this->setVelocity(this->getVelocity() + BBOC::Vector2d(-100., 0.));
        } else if (event.action == "shoot" && this->_hasPowerUp == false) {
            std::shared_ptr<Bullet> bullet = std::make_shared<Bullet>();
            bullet->setWorldPosition(this->getWorldPosition() + BBOC::Vector2d(35., 0.));
            BBOC::engine->getGame()->getActiveWorld().lock()->addActor<Bullet>(std::move(bullet));
        } else if (event.action == "shoot" && this->_hasPowerUp == true) {
            #if defined(BBOC_SERVER)
            auto powerUpPtr = this->_powerUp.lock();
            if (powerUpPtr) {
                powerUpPtr->shootPowerUp();
            }
            #endif
        } else if (event.action == "alternative_shoot" && this->_hasPowerUp == true) {
            #if defined(BBOC_SERVER)
            auto powerUpPtr = this->_powerUp.lock();
            if (powerUpPtr) {
                powerUpPtr->unstick();
                this->_powerUp.reset();
                this->_hasPowerUp = false;
                this->restoreCollider();
            }
            #endif
        }
    }

    void Player::keyReleasedEvent(const BBOC::InterfaceActionReleaseEvent &event) {
        if (this->_connectionId != event.connection.id)
            return;

        if (event.action == "move_up" || event.action == "move_down") {
            this->setVelocity(BBOC::Vector2d(this->getVelocity().x(), 0.));
        }
        if (event.action == "move_left" || event.action == "move_right") {
            this->setVelocity(BBOC::Vector2d(0., this->getVelocity().y()));
        }
    }

    #if defined(BBOC_SERVER)
    void Player::collisionEvent([[maybe_unused]] const BBOC::CollisionEvent &event) {
        std::shared_ptr<BBOC::Actor> actor1 = event.actor1;
        std::shared_ptr<BBOC::Actor> actor2 = event.actor2;

        if (actor2.get() == this &&
            std::dynamic_pointer_cast<Bullet>(actor1) == 0 &&
            std::dynamic_pointer_cast<PowerUp>(actor1) == 0 &&
            std::dynamic_pointer_cast<Player>(actor1) == 0 &&
            std::dynamic_pointer_cast<DualLasers>(actor1) == 0 &&
            std::dynamic_pointer_cast<BouncingLasers>(actor1) == 0 &&
            std::dynamic_pointer_cast<SpeedRounds>(actor1) == 0) {
            auto livePtr =_globalLivesCount.lock();
            if (livePtr) {
                if (livePtr->getLives() <= 0) {
                    BBOC::engine->getGame()->getActiveWorld().lock()->deleteActor(actor2->getUID());
                    return;
                }
                livePtr->setLives(livePtr->getLives() - 1);
            }
        }
    }

    void Player::updateState(double) {

        auto camera = BBOC::engine->getGame()->getActiveWorld().lock()->getCamera();
        if (this->getCameraPosition(camera).y() < 0.) {
            this->setWorldPosition(BBOC::Vector2d(this->getWorldPosition().x(), 0.));
        } else if (this->getCameraPosition(camera).y() > camera.getSize().y() - 20) {
            this->setWorldPosition(BBOC::Vector2d(this->getWorldPosition().x(), camera.getSize().y() - 20.));
        }
    }
    #endif
};
