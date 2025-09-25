#include "bboc/game/rtype/enemy/pata-pata/Pata-Pata.hpp"

#include "bboc/game/rtype/Assets.hpp"

#include "bboc/game/rtype/enemy/EnemyBullet.hpp"
#include "bboc/game/rtype/enemy/pata-pata/Scant.hpp"

#include "bboc/game/rtype/player/Player.hpp"
#include "bboc/game/rtype/player/projectile/Bullet.hpp"
#include "bboc/game/rtype/player/projectile/DualLasers.hpp"
#include "bboc/game/rtype/player/projectile/BouncingLasers.hpp"
#include "bboc/game/rtype/player/projectile/SpeedRounds.hpp"

#include "bboc/game/rtype/player/projectile/PowerUp.hpp"

#include "bboc/game/rtype/RType.hpp"

#include <bboc/engine/Engine.hpp>

#include <bboc/engine/subsystem/physics/PhysicsSubsystem.hpp>

#include "bboc/game/rtype/particle/Explosion.hpp"

#include <random>

namespace RType {
    PataPata::PataPata(BBOC::UID id) :
        BBOC::Actor(id) {
        #if defined(BBOC_SERVER)
        std::vector<BBOC::Rectangle2d> framesBasic;
        std::vector<std::vector<BBOC::Rectangle2d>> animations;
        BBOC::Point2d position(0., 0.);
        BBOC::Point2d size(33., 36.);
        framesBasic.push_back(BBOC::Rectangle2d(position, size));
        position.x() += 33.;
        framesBasic.push_back(BBOC::Rectangle2d(position, size));
        position.x() += 33.;
        framesBasic.push_back(BBOC::Rectangle2d(position, size));
        position.x() += 33.;
        framesBasic.push_back(BBOC::Rectangle2d(position, size));
        animations.push_back(framesBasic);
        
        this->addComponent<BBOC::AnimatedDrawableComponent>(200.0, animations, "PATAPATA_SPRITESHEET", true);
        this->setScale(BBOC::Vector2d(1., 1.));
        this->setRotation(0.);
        this->setFollowCamera(false);
        BBOC::Rectangle2d rectangle2 = BBOC::Rectangle2d(BBOC::Point2d(0., 0.), BBOC::Point2d(33., 15.));
        BBOC::Vector2d offset = BBOC::Vector2d(0., 12.);
        this->addComponent<BBOC::CollisionBoxComponent>(rectangle2, offset); 

        BBOC::Vector2d velocity = BBOC::Vector2d(-50., 50.);
        this->_physics = this->addComponent<BBOC::PhysicsComponent>(velocity, 1, 0.0, false);
        #endif
    }

    PataPata::~PataPata() {
        #if defined(BBOC_SERVER)
        if (auto physicsSubsystem = BBOC::engine->getSubsystem<BBOC::PhysicsSubsystem>()) {
            auto &physicsEventBus = physicsSubsystem->getEventBus();
            physicsEventBus.unsubscribe(this);
            BBOC::engine->getGame()->getActiveWorld().lock()->addActor<Explosion>(0, 1, this->getWorldPosition());
        }
        #endif
    }


    #if defined(BBOC_SERVER)
    void PataPata::initialize([[maybe_unused]] std::shared_ptr<BBOC::World> world) {
        BBOC::engine->getSubsystem<BBOC::PhysicsSubsystem>()->getEventBus().subscribe<BBOC::CollisionEvent>(this, &PataPata::collisionEvent);

        BBOC::Camera &camera = world->getCamera();
        std::random_device rd;
        std::mt19937 gen(rd());
        std::uniform_real_distribution<> dis(0, camera.getSize().y() - 50);
        this->setWorldPosition(BBOC::Vector2d(camera.getSize().x() + camera.getPosition().x(), dis(gen)));
        this->_origin = this->getCameraPosition(camera);
    }

    void PataPata::collisionEvent([[maybe_unused]] const BBOC::CollisionEvent &event) {
        std::shared_ptr<BBOC::Actor> actor1 = event.actor1;
        std::shared_ptr<BBOC::Actor> actor2 = event.actor2;

        if (actor2.get() == this &&
        (std::dynamic_pointer_cast<Player>(actor1) != 0 ||
         std::dynamic_pointer_cast<Bullet>(actor1) != 0 ||
         std::dynamic_pointer_cast<PowerUp>(actor1) != 0 ||
         std::dynamic_pointer_cast<DualLasers>(actor1) != 0 ||
         std::dynamic_pointer_cast<BouncingLasers>(actor1) != 0 ||
         std::dynamic_pointer_cast<SpeedRounds>(actor1) != 0)) {
            auto world = BBOC::engine->getGame()->getActiveWorld().lock();
            if (world) {
                world->deleteActor(actor2->getUID());
            }
        }
    }

    void PataPata::updateState([[maybe_unused]] double delta) {
        std::shared_ptr<BBOC::World> world = BBOC::engine->getGame()->getActiveWorld().lock();
        BBOC::Camera &camera = world->getCamera();

        double cameraY = this->getCameraPosition(camera).y();
        auto physicsPtr = this->_physics.lock();
        if (cameraY >= this->_origin.y() + 30 && physicsPtr && physicsPtr->getVelocity().y() > 0) {
            physicsPtr->setVelocity(BBOC::Vector2d(physicsPtr->getVelocity().x(), -physicsPtr->getVelocity().y()));
        } else if (cameraY <= this->_origin.y() - 30 && physicsPtr && physicsPtr->getVelocity().y() < 0) {
            physicsPtr->setVelocity(BBOC::Vector2d(physicsPtr->getVelocity().x(), -physicsPtr->getVelocity().y()));
        }
        if (this->getCameraPosition(camera).x() < -50)
            BBOC::engine->getGame()->getActiveWorld().lock()->deleteActor(this->getUID());

        this->_delta += delta;
        if (this->_delta < 2000){
            return;
        }
        this->_delta -= 2000;
        if (this->getCameraPosition(camera).x() < camera.getSize().x()){
            std::weak_ptr<EnemyBullet> bullet = BBOC::engine->getGame()->getActiveWorld().lock()->addActor<EnemyBullet>(0);
            auto bulletPtr = bullet.lock();
            if (bulletPtr) {
                bulletPtr->setWorldPosition(this->getWorldPosition());
                bulletPtr->setVelocity(BBOC::Vector2d(-100., 0.));
            }
        }
    }
    #endif

    void PataPata::setVelocity(const BBOC::Vector2d &velocity) {
        auto physicsPtr = this->_physics.lock();
        if (physicsPtr)
            physicsPtr->setVelocity(velocity);
    }

    BBOC::Vector2d PataPata::getVelocity() const {
        auto physicsPtr = this->_physics.lock();
        if (physicsPtr)
            return physicsPtr->getVelocity();
        return BBOC::Vector2d(0., 0.);
    }
};
