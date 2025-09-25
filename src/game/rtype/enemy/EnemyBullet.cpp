#include "bboc/game/rtype/enemy/EnemyBullet.hpp"

#include "bboc/game/rtype/enemy/pata-pata/Pata-Pata.hpp"

#include "bboc/game/rtype/Assets.hpp"

#include <bboc/engine/Engine.hpp>
#include <bboc/engine/subsystem/physics/PhysicsSubsystem.hpp>

#include "bboc/game/rtype/player/projectile/Bullet.hpp"
#include "bboc/game/rtype/player/projectile/PowerUp.hpp"
#include "bboc/game/rtype/player/projectile/DualLasers.hpp"
#include "bboc/game/rtype/player/projectile/BouncingLasers.hpp"
#include "bboc/game/rtype/player/projectile/SpeedRounds.hpp"

#include "bboc/game/rtype/player/Player.hpp"

namespace RType {
    EnemyBullet::EnemyBullet(BBOC::UID id) :
        BBOC::Actor(id),
        _physics(this->addComponent<BBOC::PhysicsComponent>(BBOC::Vector2d(0., 0.), 1, 0.0, false)) {
        std::vector<BBOC::Rectangle2d> frames;
        std::vector<std::vector<BBOC::Rectangle2d>> animations;
        BBOC::Point2d position(246., 84.);
        BBOC::Point2d size(20., 17.);
        frames.push_back(BBOC::Rectangle2d(position, size));
        animations.push_back(frames);
        
        this->addComponent<BBOC::AnimatedDrawableComponent>(200.0, animations, "PLAYER_SPRITESHEET", true);
        this->setWorldPosition(BBOC::Vector2d(0., 100.));
        this->setScale(BBOC::Vector2d(0.5, 0.5));
        this->setRotation(180.);
        this->setFollowCamera(false);

        BBOC::Rectangle2d rectangle2 = BBOC::Rectangle2d(BBOC::Point2d(0., 0.), BBOC::Point2d(20., 17.));
        BBOC::Vector2d offset = BBOC::Vector2d(0., 0.);
        this->addComponent<BBOC::CollisionBoxComponent>(rectangle2, offset);
    }

    #if defined(BBOC_SERVER)
    void EnemyBullet::initialize([[maybe_unused]] std::shared_ptr<BBOC::World> world) {
        BBOC::engine->getSubsystem<BBOC::PhysicsSubsystem>()->getEventBus().subscribe<BBOC::CollisionEvent>(this, &EnemyBullet::collisionEvent);
    }
    void EnemyBullet::collisionEvent([[maybe_unused]] const BBOC::CollisionEvent &event) {
        std::shared_ptr<BBOC::Actor> actor1 = event.actor1;
        std::shared_ptr<BBOC::Actor> actor2 = event.actor2;

        if (actor2.get() == this &&
            (std::dynamic_pointer_cast<Player>(actor1) != 0||
             std::dynamic_pointer_cast<Bullet>(actor1) != 0 ||
             std::dynamic_pointer_cast<PowerUp>(actor1) != 0 ||
             std::dynamic_pointer_cast<DualLasers>(actor1) != 0 ||
             std::dynamic_pointer_cast<BouncingLasers>(actor1) != 0 ||
             std::dynamic_pointer_cast<SpeedRounds>(actor1) != 0)) {
            BBOC::engine->getGame()->getActiveWorld().lock()->deleteActor(actor2->getUID());
        }
    }

    void EnemyBullet::updateState([[maybe_unused]] double delta) {
        BBOC::Camera &camera = BBOC::engine->getGame()->getActiveWorld().lock()->getCamera();

        if (this->getCameraPosition(camera).x() < 0)
            BBOC::engine->getGame()->getActiveWorld().lock()->deleteActor(this->getUID());
    }
    #endif
}
