#include "bboc/game/rtype/player/Lives.hpp"

#include "bboc/game/rtype/Assets.hpp"

namespace RType {
    Lives::Lives(BBOC::UID id) : BBOC::Actor(id)
    {
        this->setWorldPosition(BBOC::Vector2d(0., 0.));
        this->setScale(BBOC::Vector2d(1., 1.));
        this->setFollowCamera(true);

    #if defined(BBOC_SERVER)
        _lives = this->addComponent<BBOC::DrawableComponent>("LIVES", false, false);
    #endif
    }

    void Lives::updateState([[maybe_unused]] double delta) {
         #if defined(BBOC_SERVER)
        auto livesPtr = _lives.lock();
        if (livesPtr) {
            livesPtr->setOffsetX(100 - (_hp * 32));
        }
        #endif
    }
}
