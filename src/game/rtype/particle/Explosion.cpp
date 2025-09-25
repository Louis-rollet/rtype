#include "bboc/game/rtype/particle/Explosion.hpp"

#include "bboc/game/rtype/enemy/pata-pata/Pata-Pata.hpp"

#include "bboc/game/rtype/Assets.hpp"

#include <bboc/engine/Engine.hpp>
#include <bboc/engine/subsystem/physics/PhysicsSubsystem.hpp>

namespace RType {
    Explosion::Explosion(BBOC::UID id, int explosionId,[[maybe_unused]] BBOC::Vector2d position) :
        BBOC::Actor(id), explosionId(explosionId) {
        #if defined(BBOC_SERVER)
        std::vector<BBOC::Rectangle2d> frames;
        std::vector<std::vector<BBOC::Rectangle2d>> animations;
        BBOC::Point2d position_2(0., 0.);
        BBOC::Point2d size(0., 0.);
        switch (explosionId)
        {
        case 1:
            position_2 = BBOC::Point2d(128., 0.);
            size = BBOC::Point2d(33., 34.);
            frames.push_back(BBOC::Rectangle2d(position_2, size));
            for (int i = 0; i < 5; i++) {
                position_2.x() += 33.;
                frames.push_back(BBOC::Rectangle2d(position_2, size));
            }
            break;
        case 2:
            position_2 = BBOC::Point2d(1., 38.);
            size = BBOC::Point2d(65., 56.);
            frames.push_back(BBOC::Rectangle2d(position_2, size));
            for (int i = 0; i < 4; i++) {
                position_2.x() += 65.;
                frames.push_back(BBOC::Rectangle2d(position_2, size));
            }
            break;
        case 3:
            position_2 = BBOC::Point2d(0., 99.);
            size = BBOC::Point2d(65., 65.);
            frames.push_back(BBOC::Rectangle2d(position_2, size));
            for (int i = 0; i < 4; i++) {
                position_2.x() += 65.;
                frames.push_back(BBOC::Rectangle2d(position_2, size));
            }
            break;
        default:
            break;
        }
        animations.push_back(frames);
        
        this->_animation = this->addComponent<BBOC::AnimatedDrawableComponent>(225.0, animations, "EXPLOSION_SPRITESHEET", true).lock();
        this->setWorldPosition(position);
        this->setScale(BBOC::Vector2d(1., 1.));
        this->setRotation(0.);
        this->setFollowCamera(false);
        #endif
    }

    #if defined(BBOC_SERVER)
    void Explosion::updateState([[maybe_unused]] double delta) {
        BBOC::Camera &camera = BBOC::engine->getGame()->getActiveWorld().lock()->getCamera();

        if (this->getCameraPosition(camera).x() < 0)
            BBOC::engine->getGame()->getActiveWorld().lock()->deleteActor(this->getUID());

        switch (explosionId)
        {
        case 1:
            if (this->_animation->getcurrentFrameIndex() == 5)
                BBOC::engine->getGame()->getActiveWorld().lock()->deleteActor(this->getUID());
            break;
        case 2:
            if (this->_animation->getcurrentFrameIndex() == 4)
                BBOC::engine->getGame()->getActiveWorld().lock()->deleteActor(this->getUID());
            break;
        case 3:
            if (this->_animation->getcurrentFrameIndex() == 4)
                BBOC::engine->getGame()->getActiveWorld().lock()->deleteActor(this->getUID());
            break;
        default:
            break;
        }
    }
    #endif
}
