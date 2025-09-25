#include "bboc/game/rtype/enemy/dobkeratops/Dobkeratops.hpp"

#include <bboc/engine/subsystem/network/NetworkSubsystem.hpp>
#include <bboc/engine/subsystem/physics/PhysicsSubsystem.hpp>

#include "bboc/game/rtype/enemy/dobkeratops/DobkeBullet.hpp"

#include "bboc/game/rtype/player/Player.hpp"
#include "bboc/game/rtype/player/projectile/Bullet.hpp"
#include "bboc/game/rtype/player/projectile/DualLasers.hpp"
#include "bboc/game/rtype/player/projectile/BouncingLasers.hpp"
#include "bboc/game/rtype/player/projectile/SpeedRounds.hpp"

#include "bboc/game/rtype/particle/Explosion.hpp"

#include "bboc/game/rtype/event/ChangeWorldEvent.hpp"

#include <bboc/engine/Engine.hpp>

#include <spdlog/spdlog.h>

namespace RType {
    Dobkeratops::Dobkeratops(BBOC::UID id) :
        BBOC::Actor(id)
    {
        #if defined(BBOC_SERVER)
        std::vector<BBOC::Rectangle2d> animationBasic;
        std::vector<std::vector<BBOC::Rectangle2d>> animations;
        BBOC::Point2d position(27., 1.);
        BBOC::Point2d size(155., 204.);
        BBOC::Point2d position2(68., 342.);
        BBOC::Point2d size2(34., 30.);
        animationBasic.push_back(BBOC::Rectangle2d(position, size));
        position.x() = 189.;
        animationBasic.push_back(BBOC::Rectangle2d(position, size));
        position.x() = 351.;
        animationBasic.push_back(BBOC::Rectangle2d(position, size));
        position.x() = 189.;
        animationBasic.push_back(BBOC::Rectangle2d(position, size));
        position.x() = 27.;
        animationBasic.push_back(BBOC::Rectangle2d(position, size));
        animations.push_back(animationBasic);

        this->setFollowCamera(false);

        std::weak_ptr<BBOC::AnimatedDrawableComponent> animation = this->addComponent<BBOC::AnimatedDrawableComponent>(200, animations, "DOBKERATOPS_SPRITESHEET", true);
        
        std::vector<std::vector<BBOC::Rectangle2d>> animationsHeads;

        std::vector<BBOC::Rectangle2d> animationsHead;
        
        BBOC::Point2d positionHead(471. + 33. * 5., 1928.);
        BBOC::Point2d sizeHead(33., 32.);

        for (int i = 0; i < 6; i++) {
            animationsHead.push_back(BBOC::Rectangle2d(positionHead, sizeHead));
            positionHead.x() -= 33.;
        }

        positionHead.x() = 569. + 33 * 2;
        positionHead.y() = 1964.;

        for (int i = 0; i < 3; i++) {
            animationsHead.push_back(BBOC::Rectangle2d(positionHead, sizeHead));
            positionHead.x() -= 33.;
        }

        for (int i = 2; i >= 0; i--) {
            positionHead.x() += 33.;
            animationsHead.push_back(BBOC::Rectangle2d(positionHead, sizeHead));
        }

        positionHead.x() = 471.;
        positionHead.y() = 1928.;

        for (int i = 5; i >= 0; i--) {
            animationsHead.push_back(BBOC::Rectangle2d(positionHead, sizeHead));
            positionHead.x() += 33.;
        }

        animationsHeads.push_back(animationsHead);

        this->_animationHead = this->addComponent<BBOC::AnimatedDrawableComponent>(300, animationsHeads, "DOBKERATOPS_SPRITESHEET", true).lock();
        this->_animationHead->setOffsetX(72.);
        this->_animationHead->setOffsetY(95.);
        this->setScale(BBOC::Vector2d(1., 1.));
        this->setRotation(0.);

        _collisionBoxHead = this->addComponent<BBOC::CollisionBoxComponent>
            (BBOC::Rectangle2d(BBOC::Point2d(0., 0.), BBOC::Point2d(111., 88.)), BBOC::Point2d(0., 0.));
        _collisionBoxBack = this->addComponent<BBOC::CollisionBoxComponent>
            (BBOC::Rectangle2d(BBOC::Point2d(0., 0.), BBOC::Point2d(60., 148.)), BBOC::Point2d(104., 54.));
        _collisionBoxBottom = this->addComponent<BBOC::CollisionBoxComponent>
            (BBOC::Rectangle2d(BBOC::Point2d(0., 0.), BBOC::Point2d(49., 38.)), BBOC::Point2d(55., 166.));
        _collisionBoxMain = this->addComponent<BBOC::CollisionBoxComponent>
            (BBOC::Rectangle2d(BBOC::Point2d(0., 0.), BBOC::Point2d(32., 32.)), BBOC::Point2d(72., 94.));

        _physics = this->addComponent<BBOC::PhysicsComponent>(BBOC::Vector2d(-10., 0.), 1, 0.0, false);
        #endif
    }

    Dobkeratops::~Dobkeratops() {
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
        }

        BBOC::engine->getEventBus().emit<ChangeWorldEvent>(1);
        #endif
    }

    #if defined(BBOC_SERVER)
    void Dobkeratops::initialize([[maybe_unused]] std::shared_ptr<BBOC::World> world) {
        BBOC::engine->getSubsystem<BBOC::PhysicsSubsystem>()->getEventBus().subscribe<BBOC::CollisionEvent>(this, &Dobkeratops::collisionEvent);
        // _tails.push_back(
        //     world->addActor<DobkeTail>(
        //         0, BBOC::Rectangle2d(BBOC::Point2d(543., 2000.), BBOC::Point2d(18., 15.))));
        // for (int i = 0; i < 6; i++) {
        //     _tails.push_back(
        //         world->addActor<DobkeTail>(
        //             0, BBOC::Rectangle2d(BBOC::Point2d(543. + (i + 1) * 18, 2000.), BBOC::Point2d(18., 15.))));
        // }
        // int i = 0;
        // for (auto &tail : _tails) {
        //     tail.lock()->setWorldPosition(this->getWorldPosition() + BBOC::Vector2d(48. - i * 9., 174.));
        //     // tail.lock()->setVelocity(BBOC::Vector2d(0., 5.));
        //     i++;
        // }
    }

    void Dobkeratops::collisionEvent(const BBOC::CollisionEvent &event) {
        std::shared_ptr<BBOC::Actor> actor1 = event.actor1;
        std::shared_ptr<BBOC::Actor> actor2 = event.actor2;

        if (actor2.get() == this &&
        (std::dynamic_pointer_cast<Player>(actor1) != 0 ||
         std::dynamic_pointer_cast<Bullet>(actor1) != 0 ||
         std::dynamic_pointer_cast<DualLasers>(actor1) != 0 ||
         std::dynamic_pointer_cast<BouncingLasers>(actor1) != 0 ||
         std::dynamic_pointer_cast<SpeedRounds>(actor1) != 0)) {
            auto collision = event.collisionBox2;
            auto head = _collisionBoxHead.lock();
            auto back = _collisionBoxBack.lock();
            auto bottom = _collisionBoxBottom.lock();
            auto main = _collisionBoxMain.lock();

            // if (collision == head) {
            //     spdlog::info("Collision with head");
            // }
            // if (collision == back) {
            //     spdlog::info("Collision with back");
            // }
            // if (collision == bottom) {
            //     spdlog::info("Collision with bottom");
            // }
            if (collision == main) {
                if (this->_animationHead->getcurrentFrameIndex() != 1){
                    this->_hp--;
                    spdlog::info("Collision with Dobkeratops and hp = {}", this->_hp);
                }
                if (this->_hp <= 0) {
                    BBOC::engine->getGame()->getActiveWorld().lock()->deleteActor(this->getUID());
                }
            }
        }
    }
    #endif

    #if defined(BBOC_SERVER)
    void Dobkeratops::updateState(double delta) {
        if (BBOC::engine->getGame()->getActiveWorld().lock()->getCamera().getPosition().x() +
                BBOC::engine->getGame()->getActiveWorld().lock()->getCamera().getSize().x() <
                    this->getWorldPosition().x() + 100) {
            return;
        }
        this->_physics.lock()->setVelocity(BBOC::Vector2d(0., 0.));
        this->_delta += delta;
        // const double TAIL_SPACING_X = 9.0;
        // const double TAIL_SPACING_Y = 7.0;
        // const double BASE_WAVE_SPEED = 20.0;
        // const double BASE_WAVE_AMPLITUDE = 50.0;
        // const double WAVE_FREQUENCY = 2.0;
        // const double BOSS_TAIL_OFFSET_X = 48.0;
        // const double BOSS_TAIL_OFFSET_Y = 174.0;
        
        // BBOC::Vector2d bossPosition = this->getWorldPosition();
        
        // double waveOffset = this->_delta * 0.001 * BASE_WAVE_SPEED;

        // for (size_t i = 0; i < _tails.size(); ++i) {
        //     auto tailPtr = _tails[i].lock();
        //     if (!tailPtr) continue;

        //     double baseX = bossPosition.x() + BOSS_TAIL_OFFSET_X + (i * TAIL_SPACING_X);
        //     double baseY = bossPosition.y() + BOSS_TAIL_OFFSET_Y + (i * TAIL_SPACING_Y);

        //     double amplitude = BASE_WAVE_AMPLITUDE * (1.0 - (i * 0.1));
        //     double phase = waveOffset - (i * 0.5);
        //     double targetY = baseY + amplitude * std::sin(phase * WAVE_FREQUENCY);

        //     BBOC::Vector2d currentPos = tailPtr->getWorldPosition();
        //     double distanceToTarget = targetY - currentPos.y();
        //     double velocityY = distanceToTarget * 5.0;
            
        //     BBOC::Vector2d currentVelocity = tailPtr->getVelocity();
        //     double velocityX = currentVelocity.x();
            
        //     tailPtr->setVelocity(BBOC::Vector2d(velocityX, velocityY));
        // }
        if (this->_animationHead->getcurrentFrameIndex() == 0) {
            fired = 0;
        }
        if (this->_delta >= 100.) {
            this->_delta = 0.;
            if (this->_animationHead->getcurrentFrameIndex() >= 8 && this->_animationHead->getcurrentFrameIndex() <= 11 && fired < 5) {
                auto bulletPtr = BBOC::engine->getGame()->getActiveWorld().lock()->addActor<DobkeBullet>();
                bulletPtr.lock()->setWorldPosition(this->getWorldPosition() + BBOC::Vector2d(72., 94.));
                bulletPtr.lock()->setVelocity(BBOC::Vector2d(-150., 0.));
                fired += 1;
            }
        }
    }
    #endif
}