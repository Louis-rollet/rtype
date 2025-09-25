#include "bboc/game/rtype/enemy/pata-pata/Scant.hpp"

#include "bboc/game/rtype/Assets.hpp"

#include <bboc/engine/Engine.hpp>

#include "bboc/game/rtype/enemy/EnemyBullet.hpp"

#include "bboc/game/rtype/player/projectile/PowerUp.hpp"

#include "bboc/game/rtype/RType.hpp"

#include "bboc/game/rtype/player/projectile/Bullet.hpp"
#include "bboc/game/rtype/player/projectile/DualLasers.hpp"
#include "bboc/game/rtype/player/projectile/BouncingLasers.hpp"
#include "bboc/game/rtype/player/projectile/SpeedRounds.hpp"

#include "bboc/game/rtype/player/Player.hpp"

#include "bboc/game/rtype/particle/Explosion.hpp"

#include <random>

namespace RType {
    Scant::Scant(BBOC::UID id) :
        BBOC::Actor(id),
        _hp(3) {
        std::vector<BBOC::Rectangle2d> framesBasic;
        std::vector<std::vector<BBOC::Rectangle2d>> animations;
        BBOC::Point2d position(0., 0.);
        BBOC::Point2d size(50., 57.);
        framesBasic.push_back(BBOC::Rectangle2d(position, size));
        // position.x() += 50;
        // size = BBOC::Point2d(62, 57);
        // framesBasic.push_back(BBOC::Rectangle2d(position, size));
        // position.x() += 62;
        // size = BBOC::Point2d(54, 57);
        // framesBasic.push_back(BBOC::Rectangle2d(position, size));
        // position.x() += 54;
        // size = BBOC::Point2d(54, 57);
        // framesBasic.push_back(BBOC::Rectangle2d(position, size));
        // position.x() += 54;
        // size = BBOC::Point2d(62, 57);
        // framesBasic.push_back(BBOC::Rectangle2d(position, size));
        // position.x() += 62;
        // size = BBOC::Point2d(50, 57);
        // framesBasic.push_back(BBOC::Rectangle2d(position, size));
        animations.push_back(framesBasic);
        
        this->addComponent<BBOC::AnimatedDrawableComponent>(200.0, animations, "SCANT_SPRITESHEET", true);
        this->_origin = this->getWorldPosition();
        this->setScale(BBOC::Vector2d(1., 1.));
        this->setRotation(0.);
        this->setFollowCamera(false);
        BBOC::Rectangle2d rectangle2 = BBOC::Rectangle2d(BBOC::Point2d(0., 0.), BBOC::Point2d(50., 57.));
        BBOC::Vector2d offset = BBOC::Vector2d(0., 0.);
        this->addComponent<BBOC::CollisionBoxComponent>(rectangle2, offset); 

        BBOC::Vector2d velocity = BBOC::Vector2d(-50., 0.);
        this->_physics = this->addComponent<BBOC::PhysicsComponent>(velocity, 1, 0.0, false);
    }

    Scant::~Scant() {
        #if defined(BBOC_SERVER)
        if (auto physicsSubsystem = BBOC::engine->getSubsystem<BBOC::PhysicsSubsystem>()) {
            physicsSubsystem->getEventBus().unsubscribe(this);

            auto world = BBOC::engine->getGame()->getActiveWorld().lock();
            if (world) {
                world->addActor<Explosion>(0, 2, this->getWorldPosition());
                world->addActor<PowerUp>(0, 3, this->getWorldPosition());
            }
        }
        #endif
    }

    #if defined(BBOC_SERVER)
    void Scant::initialize([[maybe_unused]] std::shared_ptr<BBOC::World> world) {
        BBOC::engine->getSubsystem<BBOC::PhysicsSubsystem>()->getEventBus().subscribe<BBOC::CollisionEvent>(this, &Scant::collisionEvent);
        BBOC::Camera &camera = world->getCamera();
        std::random_device rd;
        std::mt19937 gen(rd());
        std::uniform_real_distribution<> dis(0, camera.getSize().y() - 50);
        this->setWorldPosition(BBOC::Vector2d(camera.getSize().x() + camera.getPosition().x(), dis(gen)));
    }
    #endif

    #if defined(BBOC_SERVER)
    void Scant::collisionEvent([[maybe_unused]] const BBOC::CollisionEvent &event) {
        std::shared_ptr<BBOC::Actor> actor1 = event.actor1;
        std::shared_ptr<BBOC::Actor> actor2 = event.actor2;

        if (actor2.get() == this &&
        (std::dynamic_pointer_cast<Bullet>(actor1) != 0 ||
         std::dynamic_pointer_cast<Player>(actor1) != 0 ||
         std::dynamic_pointer_cast<DualLasers>(actor1) != 0 ||
         std::dynamic_pointer_cast<BouncingLasers>(actor1) != 0 ||
         std::dynamic_pointer_cast<SpeedRounds>(actor1) != 0)) {
            auto world = BBOC::engine->getGame()->getActiveWorld().lock();
            if (!world) return;
            if (this->_hp <= 0) {
                world->deleteActor(actor2->getUID());
            } else {
                this->_hp--;
            }
        }
    }
    #endif

    #if defined(BBOC_SERVER)
    void Scant::updateState([[maybe_unused]] double delta) {
        this->_delta += delta;
        auto world = BBOC::engine->getGame()->getActiveWorld().lock();
        if (!world) return;

        BBOC::Camera &camera = world->getCamera();

        if (this->getCameraPosition(camera).x() < -50) {
            world->deleteActor(this->getUID());
            return;
        }

        std::shared_ptr<RType> game = std::dynamic_pointer_cast<RType>(BBOC::engine->getGame());
        std::map<size_t, std::weak_ptr<Player>> players = game->getPlayers();
        if (players.empty())
            return;

        auto player = players.begin()->second.lock();
        if (!player)
            return;

        auto physicsPtr = this->_physics.lock();
        if (!physicsPtr)
            return;

        if (player->getWorldPosition().y() - 57 / 2 > this->getWorldPosition().y())
            physicsPtr->setVelocity(BBOC::Vector2d(physicsPtr->getVelocity().x(), 50.));
        else if (player->getWorldPosition().y() - 57 / 2 < this->getWorldPosition().y())
            physicsPtr->setVelocity(BBOC::Vector2d(physicsPtr->getVelocity().x(), -50.));
        else
            physicsPtr->setVelocity(BBOC::Vector2d(0., 0.));

        if (this->_delta < 2000) {
            return;
        }
        this->_delta = 0;
        if (physicsPtr->getVelocity().x() != 0.)
            physicsPtr->setVelocity(BBOC::Vector2d(0., physicsPtr->getVelocity().y()));
        else
            physicsPtr->setVelocity(BBOC::Vector2d(-10., physicsPtr->getVelocity().y()));
    }
    #endif

    void Scant::setVelocity(const BBOC::Vector2d &velocity) {
        auto physicsPtr = this->_physics.lock();
        if (physicsPtr)
            physicsPtr->setVelocity(velocity);
    }

    BBOC::Vector2d Scant::getVelocity() const {
        auto physicsPtr = this->_physics.lock();
        if (physicsPtr)
            return physicsPtr->getVelocity();
        return BBOC::Vector2d(0., 0.);
    }
};
