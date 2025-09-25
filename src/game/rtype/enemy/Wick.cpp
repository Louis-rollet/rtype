#include "bboc/game/rtype/Assets.hpp"

#include "bboc/game/rtype/enemy/EnemyBullet.hpp"
#include "bboc/game/rtype/enemy/Wick.hpp"
#include "bboc/game/rtype/player/projectile/Bullet.hpp"

#include "bboc/game/rtype/player/projectile/PowerUp.hpp"

#include "bboc/game/rtype/RType.hpp"

#include <bboc/engine/Engine.hpp>

#include <bboc/engine/subsystem/physics/event/CollisionEvent.hpp>
#include <bboc/engine/subsystem/physics/PhysicsSubsystem.hpp>

#include "bboc/game/rtype/particle/Explosion.hpp"

#include <random>

namespace RType {
    Wick::Wick(BBOC::UID id) :
        BBOC::Actor(id) {
        #if defined(BBOC_SERVER)
        std::vector<BBOC::Rectangle2d> framesBasic;
        std::vector<std::vector<BBOC::Rectangle2d>> animations;
        BBOC::Point2d position(273., 12.);
        BBOC::Point2d size(16., 9.);
        framesBasic.push_back(BBOC::Rectangle2d(position, size));
        position.x() = 290.;
        framesBasic.push_back(BBOC::Rectangle2d(position, size));
        position.x() = 307.;
        framesBasic.push_back(BBOC::Rectangle2d(position, size));
        position.x() = 324.;
        framesBasic.push_back(BBOC::Rectangle2d(position, size));
        animations.push_back(framesBasic);

        this->addComponent<BBOC::AnimatedDrawableComponent>(200, animations, "WICK_SPRITESHEET", true);
        this->setScale(BBOC::Vector2d(1., 1.));
        this->setRotation(0.);
        this->setFollowCamera(false);
        BBOC::Rectangle2d rectangle2 = BBOC::Rectangle2d(BBOC::Point2d(0., 0.), BBOC::Point2d(15., 9.));
        BBOC::Vector2d offset = BBOC::Vector2d(0., 0.);
        this->addComponent<BBOC::CollisionBoxComponent>(rectangle2, offset); 
        BBOC::Vector2d velocity = BBOC::Vector2d(-200., 0.);
        this->_physics = this->addComponent<BBOC::PhysicsComponent>(velocity, 1, 0.0, false);
        #endif
    }

    Wick::~Wick() {
        #if defined(BBOC_SERVER)
        if (auto physicsSubsystem = BBOC::engine->getSubsystem<BBOC::PhysicsSubsystem>()) {
            auto &physicsEventBus = physicsSubsystem->getEventBus();
            physicsEventBus.unsubscribe(this);
            BBOC::engine->getGame()->getActiveWorld().lock()->addActor<Explosion>(0, 1, this->getWorldPosition());
        }
        #endif
    }

    #if defined(BBOC_SERVER)
    void Wick::initialize([[maybe_unused]] std::shared_ptr<BBOC::World> world) {
        BBOC::Camera &camera = world->getCamera();
        std::random_device rd;
        std::mt19937 gen(rd());
        std::uniform_real_distribution<> dis(0, camera.getSize().y() - 50);
        this->setWorldPosition(BBOC::Vector2d(camera.getSize().x() + camera.getPosition().x(), dis(gen)));
        this->_origin = this->getWorldPosition();
        auto &physicsEventBus = BBOC::engine->getSubsystem<BBOC::PhysicsSubsystem>()->getEventBus();
        physicsEventBus.subscribe<BBOC::CollisionEvent>(this, &Wick::collisionEvent);
    }

    void Wick::collisionEvent([[maybe_unused]] const BBOC::CollisionEvent &event) {
        std::shared_ptr<BBOC::Actor> actor1 = event.actor1;
        std::shared_ptr<BBOC::Actor> actor2 = event.actor2;

        if (actor2.get() == this && (std::dynamic_pointer_cast<Player>(actor1) != 0
            || std::dynamic_pointer_cast<Bullet>(actor1) != 0)) {
            auto world = BBOC::engine->getGame()->getActiveWorld().lock();
            if (world) {
                world->deleteActor(actor2->getUID());
            }
        }
    }

    void Wick::updateState([[maybe_unused]] double delta) {
        std::shared_ptr<BBOC::World> world = BBOC::engine->getGame()->getActiveWorld().lock();
        BBOC::Camera &camera = world->getCamera();

        if (this->getCameraPosition(camera).y() >= this->_origin.y() + 50 || this->getCameraPosition(camera).y() <= _origin.y() - 50) {
            auto physicsPtr = this->_physics.lock();
            if (physicsPtr)
                physicsPtr->setVelocity(BBOC::Vector2d(physicsPtr->getVelocity().x(), -physicsPtr->getVelocity().y()));
        }
        if (this->getCameraPosition(camera).x() < -50)
            BBOC::engine->getGame()->getActiveWorld().lock()->deleteActor(this->getUID());
    }
    #endif

    void Wick::setVelocity(const BBOC::Vector2d &velocity) {
        auto physicsPtr = this->_physics.lock();
        if (physicsPtr)
            physicsPtr->setVelocity(velocity);
    }

    BBOC::Vector2d Wick::getVelocity() const {
        auto physicsPtr = this->_physics.lock();
        if (physicsPtr)
            return physicsPtr->getVelocity();
        return BBOC::Vector2d(0., 0.);
    }
};
