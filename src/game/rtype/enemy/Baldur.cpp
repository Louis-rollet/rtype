#include "bboc/game/rtype/Assets.hpp"

#include "bboc/game/rtype/enemy/EnemyBullet.hpp"
#include "bboc/game/rtype/enemy/Baldur.hpp"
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
    Baldur::Baldur(BBOC::UID id, bool isreversed) :
        BBOC::Actor(id), _isReversed(isreversed) {
        #if defined(BBOC_SERVER)
        std::vector<BBOC::Rectangle2d> frames_basic;
        std::vector<BBOC::Rectangle2d> frames_open;
        std::vector<BBOC::Rectangle2d> frames_close;
        std::vector<std::vector<BBOC::Rectangle2d>> animations;
        BBOC::Point2d position(0., 0.);
        if (_isReversed)
            position.y() += 67.;
        BBOC::Point2d size(66., 65.);
        frames_basic.push_back(BBOC::Rectangle2d(position, size));
        animations.push_back(frames_basic);
        
        position.x() = 65.;
        frames_open.push_back(BBOC::Rectangle2d(position, size));
        position.x() = 130.;
        frames_open.push_back(BBOC::Rectangle2d(position, size));
        position.x() = 195.;
        frames_open.push_back(BBOC::Rectangle2d(position, size));
        animations.push_back(frames_open);

        position.x() = 261.;
        frames_close.push_back(BBOC::Rectangle2d(position, size));
        position.x() = 327.;
        frames_close.push_back(BBOC::Rectangle2d(position, size));
        position.x() = 391.;
        frames_close.push_back(BBOC::Rectangle2d(position, size));
        position.x() = 456.;
        frames_close.push_back(BBOC::Rectangle2d(position, size));
        animations.push_back(frames_close);

        std::weak_ptr<BBOC::AnimatedDrawableComponent> animation_frames = this->addComponent<BBOC::AnimatedDrawableComponent>(300, animations, "BALDUR_SPRITESHEET", true);
        animation_frames.lock()->setLoop(false); // changer foncs setAnimationLoop to false
        animation_frames.lock()->setState(0);
        
        this->setScale(BBOC::Vector2d(1., 1.));
        this->setRotation(0.);
        this->setFollowCamera(false);
        BBOC::Rectangle2d rectangle2 = BBOC::Rectangle2d(BBOC::Point2d(0., 0.), BBOC::Point2d(36., 42.));
        BBOC::Vector2d offset = BBOC::Vector2d(15., 23.);
        if (_isReversed)
            offset = BBOC::Vector2d(15., 0.);
        this->addComponent<BBOC::CollisionBoxComponent>(rectangle2, offset); 

        BBOC::Vector2d velocity = BBOC::Vector2d(0., 0.);
        this->_physics = this->addComponent<BBOC::PhysicsComponent>(velocity, 1, 0.0, false);
        #endif
    }

    Baldur::~Baldur() {
        #if defined(BBOC_SERVER)
        if (auto physicsSubsystem = BBOC::engine->getSubsystem<BBOC::PhysicsSubsystem>()) {
            auto &physicsEventBus = physicsSubsystem->getEventBus();
            physicsEventBus.unsubscribe(this);
            auto world = BBOC::engine->getGame()->getActiveWorld().lock();
            if (world) {
                world->addActor<Explosion>(0, 3, this->getWorldPosition());
                world->addActor<PowerUp>(0, 5, this->getWorldPosition());
            }
        }
        #endif
    }

    #if defined(BBOC_SERVER)
    void Baldur::initialize([[maybe_unused]] std::shared_ptr<BBOC::World> world) {
        BBOC::Camera &camera = world->getCamera();
        std::random_device rd;
        std::mt19937 gen(rd());
        std::uniform_real_distribution<> dis(0, camera.getSize().y() - 50);
        this->setWorldPosition(BBOC::Vector2d(camera.getSize().x() + camera.getPosition().x(), dis(gen)));
        this->_origin = this->getWorldPosition();
        auto &physicsEventBus = BBOC::engine->getSubsystem<BBOC::PhysicsSubsystem>()->getEventBus();
        physicsEventBus.subscribe<BBOC::CollisionEvent>(this, &Baldur::collisionEvent);
    }


    void Baldur::collisionEvent([[maybe_unused]] const BBOC::CollisionEvent &event) {
        std::shared_ptr<BBOC::Actor> actor1 = event.actor1;
        std::shared_ptr<BBOC::Actor> actor2 = event.actor2;

        if (actor2.get() == this && (std::dynamic_pointer_cast<Player>(actor1) != 0
            || std::dynamic_pointer_cast<Bullet>(actor1) != 0)) {
            auto world = BBOC::engine->getGame()->getActiveWorld().lock();
            if (world) {
                _live--;
                if (_live <= 0) {
                    _isDead = true;
                    world->deleteActor(this->getUID());
                }
            }
        }
    }

    void Baldur::updateState([[maybe_unused]] double delta) {
        std::shared_ptr<BBOC::World> world = BBOC::engine->getGame()->getActiveWorld().lock();
        BBOC::Camera &camera = world->getCamera();

        if (this->getCameraPosition(camera).x() < -70)
            BBOC::engine->getGame()->getActiveWorld().lock()->deleteActor(this->getUID());
        
        if (this->getWorldPosition().x() - camera.getPosition().x() <= 200. && !_isOpened && !_hasSpawned) {
            auto animation_frames = this->getComponent<BBOC::AnimatedDrawableComponent>();
            if (animation_frames)
                animation_frames->setState(1);
            _isOpened = true;
            _delta = 2000.;
        }

        _delta += delta;
        if (_isOpened && !_hasSpawned) {
            if (_delta >= 3000.) {
                _delta = 0.;
                std::weak_ptr<Zoydo> zoydo = BBOC::engine->getGame()->getActiveWorld().lock()->addActor<Zoydo>(0);
                auto zoydoPtr = zoydo.lock();
                if (zoydoPtr) {
                    if (_isReversed) {
                        zoydoPtr->setWorldPosition(BBOC::Vector2d(this->getWorldPosition().x() + 66 / 4, this->getWorldPosition().y() + 67. / 3));
                        zoydoPtr->setVelocity(BBOC::Vector2d(0., 100.));
                    } else {
                        zoydoPtr->setWorldPosition(BBOC::Vector2d(this->getWorldPosition().x() + 66 / 4, this->getWorldPosition().y() + 67. / 3));
                        zoydoPtr->setVelocity(BBOC::Vector2d(0., -100.));
                    }
                    _hasSpawningNb++;
                }
            }
        }

        if (!_hasSpawned && _hasSpawningNb >= 3) {
            _hasSpawned = true;
        }

        if (_hasSpawned && _isOpened) {
            auto animation_frames = this->getComponent<BBOC::AnimatedDrawableComponent>();
            if (animation_frames) {
                animation_frames->setState(2);
                _isOpened = false;
            }
        }
    }
    #endif

    void Baldur::setVelocity(const BBOC::Vector2d &velocity) {
        auto physicsPtr = this->_physics.lock();
        if (physicsPtr)
            physicsPtr->setVelocity(velocity);
    }

    BBOC::Vector2d Baldur::getVelocity() const {
        auto physicsPtr = this->_physics.lock();
        if (physicsPtr)
            return physicsPtr->getVelocity();
        return BBOC::Vector2d(0., 0.);
    }
};
