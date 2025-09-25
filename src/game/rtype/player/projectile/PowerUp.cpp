#include "bboc/game/rtype/player/projectile/PowerUp.hpp"

#include "bboc/engine/Engine.hpp"
#include "bboc/engine/subsystem/physics/event/CollisionEvent.hpp"
#include "bboc/engine/subsystem/physics/PhysicsSubsystem.hpp"
#include "bboc/game/rtype/player/Player.hpp"
#include "bboc/game/rtype/player/projectile/DualLasers.hpp"
#include "bboc/game/rtype/player/projectile/BouncingLasers.hpp"
#include "bboc/game/rtype/player/projectile/SpeedRounds.hpp"

#include "bboc/game/rtype/Assets.hpp"

namespace RType {
    PowerUp::PowerUp(BBOC::UID id, int type,[[maybe_unused]] BBOC::Vector2d spawnPosition) : BBOC::Actor(id), _type(type) {
        this->setWorldPosition(spawnPosition);
        BBOC::Rectangle2d rectangle = BBOC::Rectangle2d(BBOC::Point2d(0., 0.), BBOC::Point2d(24., 24.));
        BBOC::Vector2d offset = BBOC::Vector2d(0., 0.);
        _collisionBox = this->addComponent<BBOC::CollisionBoxComponent>(rectangle, offset);

        #if defined(BBOC_SERVER)
        auto &physicsEventBus = BBOC::engine->getSubsystem<BBOC::PhysicsSubsystem>()->getEventBus();
        physicsEventBus.subscribe<BBOC::CollisionEvent>(this, &PowerUp::collisionEvent);
        #endif

        this->setScale(BBOC::Vector2d(1., 1.));
        this->setFollowCamera(true);

        initializeSprite();
    }

    PowerUp::~PowerUp() {
        #if defined(BBOC_SERVER)
        auto &physicsEventBus = BBOC::engine->getSubsystem<BBOC::PhysicsSubsystem>()->getEventBus();
        physicsEventBus.unsubscribe(this);
        #endif
    }

    void PowerUp::stickToPlayer(std::weak_ptr<Player> player, bool side) {
        auto playerPtr = player.lock();
        if (!playerPtr) return;

        auto world = BBOC::engine->getGame()->getActiveWorld().lock();
        if (!world) return;

        auto actorPtr = world->getActor(this->getUID()).lock();
        auto powerUpPtr = std::dynamic_pointer_cast<PowerUp>(actorPtr);
        if (!powerUpPtr) return;

        playerPtr->setPowerUp(powerUpPtr);
        this->_player = player;
        this->_isStuck = true;
        if (side) {
            this->_isStuckLeft = true;
            auto animationPtr = this->_powerUp.lock();
            if (animationPtr)
                animationPtr->setState(1);
        } else {
            this->_isStuckRight = true;
            auto animationPtr = this->_powerUp.lock();
            if (animationPtr)
                animationPtr->setState(0);
        }
    }

    void PowerUp::unstick() {
        _cooldown = 500.;
        _isCoolingDown = true;

        _isStuck = false;
        _isStuckLeft = false;
        _isStuckRight = false;
        _player.reset();
    }

    void PowerUp::initializeSprite() {
        switch (_type) {
            case 0:
                setSpriteForcePod();
                break;
            case 1:
                setSpriteShield();
                break;
            case 2:
                setSpriteSpeed();
                break;
            case 3:
                setSpriteDualLasers();
                break;
            case 4:
                setSpriteTurret();
                break;
            case 5:
                setSpriteBouncingLasers();
                break;
            default:
                setSpriteForcePod();
                break;
        }
    }

    #if defined(BBOC_SERVER)
    void PowerUp::updateState(double delta) {
        switch (_type) {
            case 0:
                updateStateForcePod(delta);
                break;
            case 1:
                updateStateForcePod(delta);
                // updateStateShield(delta);
                break;
            case 2:
                updateStateSpeed(delta);
                break;
            case 3:
                updateStateDualLasers(delta);
                break;
            case 4:
                updateStateForcePod(delta);
                // updateStateTurret(delta);
                break;
            case 5:
                updateStateBouncingLasers(delta);
                break;
            default:
                updateStateForcePod(delta);
                break;
        }
    }

    void PowerUp::collisionEvent(const BBOC::CollisionEvent &event) {
        switch (_type) {
            case 0:
                collisionForcePod(event);
                break;
            case 1:
                collisionForcePod(event);
                // collisionShield(event);
                break;
            case 2:
                collisionForcePod(event);
                // collisionSpeed(event);
                break;
            case 3:
                collisionForcePod(event);
                // collisionDualLasers(event);
                break;
            case 4:
                collisionForcePod(event);
                // collisionTurret(event);
                break;
            case 5:
                collisionForcePod(event);
                // collisionBouncingLasers(event);
                break;
            default:
                collisionForcePod(event);
                // collisionForcePod(event);
                break;
        }
    }
    #endif

    void PowerUp::shootPowerUp() {
        switch (_type) {
            case 0:
                shootForcePod();
                break;
            case 1:
                shootShield();
                break;
            case 2:
                shootSpeed();
                break;
            case 3:
                shootDualLasers();
                break;
            case 4:
                shootTurret();
                break;
            case 5:
                shootBouncingLasers();
                break;
            default:
                shootForcePod();
                break;
        }
    }

    void PowerUp::setSpriteForcePod() {
        std::vector<BBOC::Rectangle2d> animationBasic;
        std::vector<std::vector<BBOC::Rectangle2d>> animations;
        BBOC::Point2d position(0., 0.);
        BBOC::Point2d size(24., 24.);
        for (int i = 0; i < 6; i++) {
            animationBasic.push_back(BBOC::Rectangle2d(position, size));
            position.x() += 24.;
        }
        animations.push_back(animationBasic);
        animations.push_back(animationBasic);
        _powerUp = this->addComponent<BBOC::AnimatedDrawableComponent>(200.0, animations, "BASIC_POWERUP_SPRITESHEET", true);
    }

    void PowerUp::setSpriteDualLasers() {
        std::vector<BBOC::Rectangle2d> animationRight;
        std::vector<BBOC::Rectangle2d> animationLeft;
        std::vector<std::vector<BBOC::Rectangle2d>> animations;
        BBOC::Point2d position(0.0, 0.0);
        BBOC::Point2d size(32.0, 28.0);
        for (int i = 0; i < 6; i++) {
            animationRight.push_back(BBOC::Rectangle2d(position, size));
            position.x() += 32.;
        }
        animations.push_back(animationRight);
        for (int i = 0; i < 6; i++) {
            animationLeft.push_back(BBOC::Rectangle2d(position, size));
            position.x() += 32.;
        }
        animations.push_back(animationLeft);
        _powerUp = this->addComponent<BBOC::AnimatedDrawableComponent>(200.0, animations, "DUAL_LASERS_SPRITESHEET", true);
    }

    void PowerUp::setSpriteBouncingLasers() {
        std::vector<BBOC::Rectangle2d> animationRight;
        std::vector<BBOC::Rectangle2d> animationLeft;
        std::vector<std::vector<BBOC::Rectangle2d>> animations;
        BBOC::Point2d position(0., 32.);
        BBOC::Point2d size(42., 32.);
        for (double i = 0.; i < 4.; i++) {
            animationLeft.push_back(BBOC::Rectangle2d(position, size));
            position.x() += 42.;
        }
        for (double i = 0.; i < 4.; i++) {
            animationRight.push_back(BBOC::Rectangle2d(position, size));
            position.x() += 42.;
        }
        animations.push_back(animationRight); // Attention, push first la droite pour le default state
        animations.push_back(animationLeft);
        _powerUp = this->addComponent<BBOC::AnimatedDrawableComponent>(150.0, animations, "BOUNCING_LASERS_SPRITESHEET", true);
    }

    void PowerUp::setSpriteShield() {
        // Add shield sprite setup
    }

    void PowerUp::setSpriteSpeed() {
        std::vector<BBOC::Rectangle2d> animationRight;
        std::vector<BBOC::Rectangle2d> animationLeft;
        std::vector<std::vector<BBOC::Rectangle2d>> animations;
        BBOC::Point2d position(0.0, 0.0);
        BBOC::Point2d size(32.0, 28.0);
        for (int i = 0; i < 6; i++) {
            animationRight.push_back(BBOC::Rectangle2d(position, size));
            position.x() += 32.;
        }
        animations.push_back(animationRight);
        for (int i = 0; i < 6; i++) {
            animationLeft.push_back(BBOC::Rectangle2d(position, size));
            position.x() += 32.;
        }
        animations.push_back(animationLeft);
        _powerUp = this->addComponent<BBOC::AnimatedDrawableComponent>(200.0, animations, "SPEED_ROUNDS_SPRITESHEET", true);
    }

    void PowerUp::setSpriteTurret() {
        // Add turret sprite setup
    }


    #if defined(BBOC_SERVER)
    void PowerUp::updateStateForcePod([[maybe_unused]] double delta) {
        if (_isCoolingDown) {
            _cooldown -= delta;
            if (_cooldown <= 0.) {
                _isCoolingDown = false;
                _cooldown = -1.;
            }
            return;
        }

        if (_isStuck) {
            auto playerPtr = this->_player.lock();
            if (playerPtr) {
                if (_isStuckRight) {
                    this->setWorldPosition(playerPtr->getWorldPosition() + BBOC::Vector2d(30., 0.));
                } else if (_isStuckLeft) {
                    this->setWorldPosition(playerPtr->getWorldPosition() - BBOC::Vector2d(22., 4.));
                }
            } else {
                this->unstick();
            }
        }
    }

    void PowerUp::updateStateBouncingLasers([[maybe_unused]] double delta) {
        if (_isCoolingDown) {
            _cooldown -= delta;
            if (_cooldown <= 0.) {
                _isCoolingDown = false;
                _cooldown = -1.;
            }
            return;
        }

        if (_isStuck) {
            auto playerPtr = this->_player.lock();
            if (playerPtr) {
                if (_isStuckRight) {
                    this->setWorldPosition(playerPtr->getWorldPosition() + BBOC::Vector2d(30., -4.));
                } else if (_isStuckLeft) {
                    this->setWorldPosition(playerPtr->getWorldPosition() - BBOC::Vector2d(40., 4.));
                }
            } else {
                this->unstick();
            }
        }
    }

    void PowerUp::updateStateDualLasers([[maybe_unused]] double delta) {
        if (_isCoolingDown) {
            _cooldown -= delta;
            if (_cooldown <= 0.) {
                _isCoolingDown = false;
                _cooldown = -1.;
            }
            return;
        }

        if (_isStuck) {
            auto playerPtr = this->_player.lock();
            if (playerPtr) {
                if (_isStuckRight) {
                    this->setWorldPosition(playerPtr->getWorldPosition() + BBOC::Vector2d(30., 0.));
                } else if (_isStuckLeft) {
                    this->setWorldPosition(playerPtr->getWorldPosition() - BBOC::Vector2d(22., 4.));
                }
            } else {
                this->unstick();
            }
        }
    }

    void PowerUp::updateStateShield([[maybe_unused]] double delta) {
        // Add shield update state
    }

    void PowerUp::updateStateSpeed([[maybe_unused]] double delta) {
        if (_isCoolingDown) {
            _cooldown -= delta;
            if (_cooldown <= 0.) {
                _isCoolingDown = false;
                _cooldown = -1.;
            }
            return;
        }

        if (_isStuck) {
            auto playerPtr = this->_player.lock();
            if (playerPtr) {
                if (_isStuckRight) {
                    this->setWorldPosition(playerPtr->getWorldPosition() + BBOC::Vector2d(30., 0.));
                } else if (_isStuckLeft) {
                    this->setWorldPosition(playerPtr->getWorldPosition() - BBOC::Vector2d(22., 4.));
                }
            } else {
                this->unstick();
            }
        }
    }

    void PowerUp::updateStateTurret([[maybe_unused]] double delta) {
        // Add turret update state
    }

    void PowerUp::collisionForcePod([[maybe_unused]] const BBOC::CollisionEvent &event) {
        if (_isCoolingDown || _isStuck) return;
        std::shared_ptr<BBOC::Actor> actor1 = event.actor1;
        std::shared_ptr<BBOC::Actor> actor2 = event.actor2;

        if (actor2.get() == this && std::dynamic_pointer_cast<Player>(actor1) != nullptr) {
            auto world = BBOC::engine->getGame()->getActiveWorld().lock();
            if (world) {
                bool side = actor1->getWorldPosition().x() > this->getWorldPosition().x();
                auto actorWeakPtr = world->getActor(actor1->getUID());
                auto actorPtr = actorWeakPtr.lock();
                auto playerPtr = std::dynamic_pointer_cast<Player>(actorPtr);
                if (!playerPtr || playerPtr->hasPowerUp())
                    return;

                std::weak_ptr<Player> playerWeakPtr = playerPtr;
                this->stickToPlayer(playerWeakPtr, side);
            }
        }
    }

    void PowerUp::collisionShield(const BBOC::CollisionEvent &event) {
        (void) event;
        // Add shield collision
    }

    void PowerUp::collisionSpeed(const BBOC::CollisionEvent &event) {
        (void) event;
        // Add speed collision
    }

    void PowerUp::collisionDualLasers(const BBOC::CollisionEvent &event) {
        (void) event;
        // Add DualLasers collision
    }

    void PowerUp::collisionTurret(const BBOC::CollisionEvent &event) {
        (void) event;
        // Add turret collision
    }

    void PowerUp::collisionBouncingLasers(const BBOC::CollisionEvent &event) {
        (void) event;
        // Add BouncingLasers collision
    }
    #endif

    void PowerUp::shootForcePod() {
        // Add force pod shoot
    }

    void PowerUp::shootDualLasers() {
        #if defined(BBOC_SERVER)
        if (_isStuckRight) {
            std::shared_ptr<DualLasers> dualLasers = std::make_shared<DualLasers>(0, true);
            dualLasers->setWorldPosition(this->getWorldPosition() + BBOC::Vector2d(10., -10.));
            BBOC::engine->getGame()->getActiveWorld().lock()->addActor<DualLasers>(std::move(dualLasers));
        } else if (_isStuckLeft) {
            std::shared_ptr<DualLasers> dualLasers = std::make_shared<DualLasers>(0, false);
            dualLasers->setWorldPosition(this->getWorldPosition() + BBOC::Vector2d(-10., -10.));
            BBOC::engine->getGame()->getActiveWorld().lock()->addActor<DualLasers>(std::move(dualLasers));
        }
        #endif
    }

    void PowerUp::shootBouncingLasers() {
        #if defined(BBOC_SERVER)
        if (_isStuckRight) {
            std::shared_ptr<BouncingLasers> bouncingLasersUp = std::make_shared<BouncingLasers>(0, 1, 1);
            std::shared_ptr<BouncingLasers> bouncingLasersDown = std::make_shared<BouncingLasers>(0, 1, -1);
            std::shared_ptr<BouncingLasers> bouncingLasersStraight = std::make_shared<BouncingLasers>(0, 1, 0);
            bouncingLasersUp->setWorldPosition(this->getWorldPosition() + BBOC::Vector2d(10., 10.));
            bouncingLasersDown->setWorldPosition(this->getWorldPosition() + BBOC::Vector2d(10., 10.));
            bouncingLasersStraight->setWorldPosition(this->getWorldPosition() + BBOC::Vector2d(10., 10.));
            BBOC::engine->getGame()->getActiveWorld().lock()->addActor<BouncingLasers>(std::move(bouncingLasersUp));
            BBOC::engine->getGame()->getActiveWorld().lock()->addActor<BouncingLasers>(std::move(bouncingLasersDown));
            BBOC::engine->getGame()->getActiveWorld().lock()->addActor<BouncingLasers>(std::move(bouncingLasersStraight));
        } else if (_isStuckLeft) {
            std::shared_ptr<BouncingLasers> bouncingLasersUp = std::make_shared<BouncingLasers>(0, -1, 1);
            std::shared_ptr<BouncingLasers> bouncingLasersDown = std::make_shared<BouncingLasers>(0, -1, -1);
            std::shared_ptr<BouncingLasers> bouncingLasersStraight = std::make_shared<BouncingLasers>(0, -1, 0);
            bouncingLasersUp->setWorldPosition(this->getWorldPosition() + BBOC::Vector2d(14., 20.));
            bouncingLasersDown->setWorldPosition(this->getWorldPosition() + BBOC::Vector2d(14., 20.));
            bouncingLasersStraight->setWorldPosition(this->getWorldPosition() + BBOC::Vector2d(14., 20.));
            BBOC::engine->getGame()->getActiveWorld().lock()->addActor<BouncingLasers>(std::move(bouncingLasersUp));
            BBOC::engine->getGame()->getActiveWorld().lock()->addActor<BouncingLasers>(std::move(bouncingLasersDown));
            BBOC::engine->getGame()->getActiveWorld().lock()->addActor<BouncingLasers>(std::move(bouncingLasersStraight));
        }
        #endif
    }

    void PowerUp::shootShield() {
        // Add shield shoot
    }

    void PowerUp::shootSpeed() {
        #if defined(BBOC_SERVER)
        if (_isStuckRight) {
            std::shared_ptr<SpeedRounds> speedRoundUp = std::make_shared<SpeedRounds>(0, 1, 1);
            std::shared_ptr<SpeedRounds> speedRoundDown = std::make_shared<SpeedRounds>(0, 1, -1);
            speedRoundUp->setWorldPosition(this->getWorldPosition() + BBOC::Vector2d(10., 10.));
            speedRoundDown->setWorldPosition(this->getWorldPosition() + BBOC::Vector2d(14., 10.));
            BBOC::engine->getGame()->getActiveWorld().lock()->addActor<SpeedRounds>(std::move(speedRoundUp));
            BBOC::engine->getGame()->getActiveWorld().lock()->addActor<SpeedRounds>(std::move(speedRoundDown));
        } else if (_isStuckLeft) {
            std::shared_ptr<SpeedRounds> speedRoundUp = std::make_shared<SpeedRounds>(0, -1, 1);
            std::shared_ptr<SpeedRounds> speedRoundDown = std::make_shared<SpeedRounds>(0, -1, -1);
            speedRoundUp->setWorldPosition(this->getWorldPosition() + BBOC::Vector2d(10., 20.));
            speedRoundDown->setWorldPosition(this->getWorldPosition() + BBOC::Vector2d(14., 20.));
            BBOC::engine->getGame()->getActiveWorld().lock()->addActor<SpeedRounds>(std::move(speedRoundUp));
            BBOC::engine->getGame()->getActiveWorld().lock()->addActor<SpeedRounds>(std::move(speedRoundDown));
        }
        #endif
    }

    void PowerUp::shootTurret() {
        // Add turret shoot
    }
}
