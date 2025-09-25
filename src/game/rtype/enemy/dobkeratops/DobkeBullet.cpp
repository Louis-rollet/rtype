#include "bboc/game/rtype/enemy/dobkeratops/DobkeBullet.hpp"

#include "bboc/game/rtype/enemy/dobkeratops/Dobkeratops.hpp"

#include "bboc/game/rtype/player/Player.hpp"
#include "bboc/game/rtype/player/projectile/Bullet.hpp"
#include "bboc/game/rtype/RType.hpp"


#include "bboc/game/rtype/Assets.hpp"

#include <bboc/engine/Engine.hpp>
#include <bboc/engine/subsystem/physics/PhysicsSubsystem.hpp>

namespace RType {
    DobkeBullet::DobkeBullet(BBOC::UID id) :
        BBOC::Actor(id),
        _physics(this->addComponent<BBOC::PhysicsComponent>(BBOC::Vector2d(0., 0.), 1, 0.0, false)) {
        std::vector<BBOC::Rectangle2d> frames;
        std::vector<std::vector<BBOC::Rectangle2d>> animations;
        BBOC::Point2d position(576., 2062.);
        BBOC::Point2d size(23., 22.);
        frames.push_back(BBOC::Rectangle2d(position, size));
        for (int i = 0; i < 3; i++) {
            position.x() += 23.;
            frames.push_back(BBOC::Rectangle2d(position, size));
        }
        animations.push_back(frames);
        
        this->addComponent<BBOC::AnimatedDrawableComponent>(200.0, animations, "DOBKERATOPS_SPRITESHEET", true);
        this->setWorldPosition(BBOC::Vector2d(0., 100.));
        this->setScale(BBOC::Vector2d(1.0, 1.0));
        this->setRotation(0.);
        this->setFollowCamera(false);

        BBOC::Rectangle2d rectangle2 = BBOC::Rectangle2d(BBOC::Point2d(0., 0.), BBOC::Point2d(22., 22.));
        BBOC::Vector2d offset = BBOC::Vector2d(0., 0.);
        this->addComponent<BBOC::CollisionBoxComponent>(rectangle2, offset);
    }

    DobkeBullet::~DobkeBullet() {
        #if defined(BBOC_SERVER)
        if (auto physicsSubsystem = BBOC::engine->getSubsystem<BBOC::PhysicsSubsystem>()) {
            physicsSubsystem->getEventBus().unsubscribe(this);
        }
        #endif
    }

    #if defined(BBOC_SERVER)
    void DobkeBullet::initialize([[maybe_unused]] std::shared_ptr<BBOC::World> world) {
        BBOC::engine->getSubsystem<BBOC::PhysicsSubsystem>()->getEventBus().subscribe<BBOC::CollisionEvent>(this, &DobkeBullet::collisionEvent);
    }

    void DobkeBullet::collisionEvent([[maybe_unused]] const BBOC::CollisionEvent &event) {
        std::shared_ptr<BBOC::Actor> actor1 = event.actor1;
        std::shared_ptr<BBOC::Actor> actor2 = event.actor2;

        if (actor2.get() == this &&
            std::dynamic_pointer_cast<Player>(actor1) != 0 &&
            std::dynamic_pointer_cast<Bullet>(actor1) != 0) {
            BBOC::engine->getGame()->getActiveWorld().lock()->deleteActor(actor2->getUID());
        }
    }

    void DobkeBullet::updateState([[maybe_unused]] double delta) {
        _delta += delta;

        BBOC::Camera &camera = BBOC::engine->getGame()->getActiveWorld().lock()->getCamera();

        if (this->getWorldPosition().x() < camera.getPosition().x() - 50){
            BBOC::engine->getGame()->getActiveWorld().lock()->deleteActor(this->getUID());
        }

        if (_delta > 500.){
            _delta = 0.;
            std::shared_ptr<RType> game = std::dynamic_pointer_cast<RType>(BBOC::engine->getGame());
            std::map<size_t, std::weak_ptr<Player>> players = game->getPlayers();
            if (players.empty())
                return;
            if (players.begin()->second.expired())
                return;
            BBOC::Vector2d playerPos = players.begin()->second.lock()->getWorldPosition();
            BBOC::Vector2d pos = this->getWorldPosition();

            double distance = pos.x() - playerPos.x();

            double factor = std::max(1.0, distance / 50.0);
            if (playerPos.y() > pos.y())
                this->_physics->setVelocity(this->_physics->getVelocity() + BBOC::Vector2d(0., 100. / factor));
            else if (playerPos.y() < pos.y())
                this->_physics->setVelocity(this->_physics->getVelocity() + BBOC::Vector2d(0., -100. / factor));
        }
    }
    #endif
}
