#include "bboc/game/rtype/Assets.hpp"

#include "bboc/game/rtype/enemy/EnemyBullet.hpp"
#include "bboc/game/rtype/enemy/Zoydo.hpp"
#include "bboc/game/rtype/player/projectile/Bullet.hpp"

#include "bboc/game/rtype/player/projectile/PowerUp.hpp"

#include "bboc/game/rtype/RType.hpp"

#include <bboc/engine/Engine.hpp>

#include <bboc/engine/subsystem/physics/event/CollisionEvent.hpp>
#include <bboc/engine/subsystem/physics/PhysicsSubsystem.hpp>

#include "bboc/game/rtype/particle/Explosion.hpp"

#include <random>

namespace RType {
    Zoydo::Zoydo(BBOC::UID id) :
        BBOC::Actor(id) {
        #if defined(BBOC_SERVER)
        std::vector<BBOC::Rectangle2d> frames_spawning;
        std::vector<BBOC::Rectangle2d> frames_hatching;
        std::vector<BBOC::Rectangle2d> frames_basic;
        std::vector<std::vector<BBOC::Rectangle2d>> animations;
        BBOC::Point2d position(0., 0.);
        BBOC::Point2d size(34., 34.);
        frames_spawning.push_back(BBOC::Rectangle2d(position, size));
        animations.push_back(frames_spawning);
        
        position.x() = 33.;
        frames_hatching.push_back(BBOC::Rectangle2d(position, size));
        position.x() = 66.;
        frames_hatching.push_back(BBOC::Rectangle2d(position, size));
        position.x() = 99.;
        frames_hatching.push_back(BBOC::Rectangle2d(position, size));
        position.y() = 33.;
        frames_hatching.push_back(BBOC::Rectangle2d(position, size));
        position.x() = 66.;
        frames_hatching.push_back(BBOC::Rectangle2d(position, size));
        position.x() = 33.;
        frames_hatching.push_back(BBOC::Rectangle2d(position, size));
        position.x() = 0.;
        frames_hatching.push_back(BBOC::Rectangle2d(position, size));
        animations.push_back(frames_hatching);

        position.x() = 0.;
        position.y() = 66.;
        frames_basic.push_back(BBOC::Rectangle2d(position, size));
        position.x() = 33.;
        frames_basic.push_back(BBOC::Rectangle2d(position, size));
        position.x() = 66.;
        frames_basic.push_back(BBOC::Rectangle2d(position, size));
        position.x() = 99.;
        frames_basic.push_back(BBOC::Rectangle2d(position, size));
        animations.push_back(frames_basic);

        std::weak_ptr<BBOC::AnimatedDrawableComponent> animation_frames = this->addComponent<BBOC::AnimatedDrawableComponent>(100, animations, "ZOYDO_SPRITESHEET", true); // 100 spawning // 250 living
        animation_frames.lock()->setLoop(false); // changer foncs setAnimationLoop to false
        animation_frames.lock()->setState(0);
        
        this->setScale(BBOC::Vector2d(1., 1.));
        this->setRotation(0.);
        this->setFollowCamera(false);
        BBOC::Rectangle2d rectangle2 = BBOC::Rectangle2d(BBOC::Point2d(0., 0.), BBOC::Point2d(22., 28.));
        BBOC::Vector2d offset = BBOC::Vector2d(6., 3.);
        this->addComponent<BBOC::CollisionBoxComponent>(rectangle2, offset); 

        BBOC::Vector2d velocity = BBOC::Vector2d(0., 0.);
        this->_physics = this->addComponent<BBOC::PhysicsComponent>(velocity, 1, 0.0, false);
        #endif
    }

    Zoydo::~Zoydo() {
        #if defined(BBOC_SERVER)
        if (auto physicsSubsystem = BBOC::engine->getSubsystem<BBOC::PhysicsSubsystem>()) {
            auto &physicsEventBus = physicsSubsystem->getEventBus();
            physicsEventBus.unsubscribe(this);
            BBOC::engine->getGame()->getActiveWorld().lock()->addActor<Explosion>(0, 1, this->getWorldPosition());
        }
        #endif
    }

    #if defined(BBOC_SERVER)
    void Zoydo::initialize([[maybe_unused]] std::shared_ptr<BBOC::World> world) {
        this->_origin = this->getWorldPosition();
        auto &physicsEventBus = BBOC::engine->getSubsystem<BBOC::PhysicsSubsystem>()->getEventBus();
        physicsEventBus.subscribe<BBOC::CollisionEvent>(this, &Zoydo::collisionEvent);
    }


    void Zoydo::collisionEvent([[maybe_unused]] const BBOC::CollisionEvent &event) {
        std::shared_ptr<BBOC::Actor> actor1 = event.actor1;
        std::shared_ptr<BBOC::Actor> actor2 = event.actor2;

        if (actor2.get() == this && (std::dynamic_pointer_cast<Player>(actor1) != 0
            || std::dynamic_pointer_cast<Bullet>(actor1) != 0)) {
            auto world = BBOC::engine->getGame()->getActiveWorld().lock();
            if (world && _hasSpawned && _hasHatched) {
                _live--;
                _isHited = true;
                _isMoving = false;
                if (_live <= 0) {
                    _isDead = true;
                    world->deleteActor(this->getUID());
                }
            }
        }
    }

    void Zoydo::updateState([[maybe_unused]] double delta) {
        std::shared_ptr<BBOC::World> world = BBOC::engine->getGame()->getActiveWorld().lock();
        BBOC::Camera &camera = world->getCamera();

        if (this->getCameraPosition(camera).x() + 34 < 0 || this->getCameraPosition(camera).y() + 34 < 0 || this->getCameraPosition(camera).y() > camera.getSize().y()
            || this->getCameraPosition(camera).x() > camera.getSize().x()) {
            BBOC::engine->getGame()->getActiveWorld().lock()->deleteActor(this->getUID());
        }

        _delta += delta;

        if (!_hasSpawned) {
            if (_delta >= 1000.) {
                _delta = 0.;
                _hasSpawned = true;
                auto animation_frames = this->getComponent<BBOC::AnimatedDrawableComponent>();
                if (animation_frames) {
                    animation_frames->setState(1);
                }
            }
        }

        if (!_hasHatched && _hasSpawned) {
            if (_delta >= 650.) {
                _delta = 0.;
                _hasHatched = true;
                _isMoving = true;
                auto animation_frames = this->getComponent<BBOC::AnimatedDrawableComponent>();
                if (animation_frames) {
                    animation_frames->setState(2);
                    animation_frames->setAnimationFramesDurations(250.);
                }
                std::random_device rd;
                std::mt19937 gen(rd());
                std::uniform_real_distribution<> dis(-50, 50);
                this->setVelocity(BBOC::Vector2d(dis(gen), this->getVelocity().y()));
            }
        }

        if (_isMoving) {
            if ((this->getWorldPosition().y() + (34 / 2)) < (camera.getSize().y() / 2) - 5) {
                this->setVelocity(BBOC::Vector2d(this->getVelocity().x(), 50.));
            } else if ((this->getWorldPosition().y() + (34 / 2)) > (camera.getSize().y() / 2) + 5) {
                this->setVelocity(BBOC::Vector2d(this->getVelocity().x(), -50.));
            } else {
                this->setVelocity(BBOC::Vector2d(0., 0.));
            }
        }

        if (_isHited) {
            this->setVelocity(BBOC::Vector2d(0., 150.));
            if (this->getWorldPosition().y() + 34 >= camera.getSize().y()) {
                _isHited = false;
                _isMoving = true;
                std::random_device rd;
                std::mt19937 gen(rd());
                std::uniform_real_distribution<> dis(-50, 50);
                this->setVelocity(BBOC::Vector2d(dis(gen), this->getVelocity().y()));
            }
        }

    }
    #endif

    void Zoydo::setVelocity(const BBOC::Vector2d &velocity) {
        auto physicsPtr = this->_physics.lock();
        if (physicsPtr)
            physicsPtr->setVelocity(velocity);
    }

    BBOC::Vector2d Zoydo::getVelocity() const {
        auto physicsPtr = this->_physics.lock();
        if (physicsPtr)
            return physicsPtr->getVelocity();
        return BBOC::Vector2d(0., 0.);
    }
};
