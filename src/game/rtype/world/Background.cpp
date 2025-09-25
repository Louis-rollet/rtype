#include "bboc/game/rtype/world/Background.hpp"
#include <bboc/engine/subsystem/interface/component/MusicComponent.hpp>

#include "bboc/game/rtype/Assets.hpp"

namespace RType {
    Background::Background(BBOC::UID id) : BBOC::Actor(id)
    {
        this->setWorldPosition(BBOC::Vector2d(0., 0.));
        this->setScale(BBOC::Vector2d(2., 2.));
        this->setRotation(0);
        this->setFollowCamera(true);
        auto musicPtr = this->addComponent<BBOC::MusicComponent>("THEME_MUSIC");
        auto music = musicPtr.lock();
        if (music) {
            music->setLoop(true);
            music->play();
        }

#if defined(BBOC_CLIENT)
        _back = this->addComponent<BBOC::DrawableComponent>("BACKGROUND_BACK", true);
        _mid = this->addComponent<BBOC::DrawableComponent>("BACKGROUND_STARS", true);
        _front = this->addComponent<BBOC::DrawableComponent>("BACKGROUND_HUGE_PLANET", true);
#endif
    }

    #if defined(BBOC_CLIENT)
    void Background::updateState(double delta) {
        auto backPtr = _back.lock();
        if (backPtr) {
            float newOffsetX = backPtr->getOffsetX() + _backspeed * (delta / 1000);
            newOffsetX = std::fmod(newOffsetX, backPtr->getTexture().getSize().x);
            backPtr->setOffsetX(newOffsetX);
        }

        auto midPtr = _mid.lock();
        if (midPtr) {
            float newOffsetX = midPtr->getOffsetX() + _midspeed * (delta / 1000);
            newOffsetX = std::fmod(newOffsetX, midPtr->getTexture().getSize().x);
            midPtr->setOffsetX(newOffsetX);
        }

        auto frontPtr = _front.lock();
        if (frontPtr) {
            float newOffsetX = frontPtr->getOffsetX() + _frontspeed * (delta / 1000);
            newOffsetX = std::fmod(newOffsetX, frontPtr->getTexture().getSize().x);
            frontPtr->setOffsetX(newOffsetX);
        }
    }
    #endif
}
