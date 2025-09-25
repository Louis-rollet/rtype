#pragma once

#include "bboc/engine/subsystem/Subsystem.hpp"

#include "bboc/engine/actor/Actor.hpp"

#include "bboc/engine/component/Component.hpp"

#include "bboc/engine/subsystem/interface/component/DrawableComponent.hpp"
#include "bboc/engine/subsystem/interface/component/AnimatedDrawableComponent.hpp"

#include "bboc/engine/subsystem/interface/component/TextComponent.hpp"

#include "bboc/engine/subsystem/interface/component/SoundComponent.hpp"
#include "bboc/engine/subsystem/interface/component/MusicComponent.hpp"

#if defined(BBOC_CLIENT)
#include <SFML/Graphics.hpp>
#include <SFML/Window.hpp>
#endif

namespace BBOC {
    class Actor;

    class InterfaceSubsystem : public Subsystem {
    public:
        static constexpr int WIDTH   = 1024;
        static constexpr int HEIGHT  = 768;
        static constexpr int SCALING = 3;

        #if defined(BBOC_CLIENT)
        static Resource DALTONISM_SHADER;
        #endif

        InterfaceSubsystem();

        #if defined(BBOC_CLIENT)
    public:
        void preUpdate() override;
        void postUpdate(double delta) override;

        void applyDaltonismShader();

    private:
        void handleNativeEvent(sf::Event &event);
        void handleDrawable(const std::shared_ptr<Actor> &actor, const std::shared_ptr<Component> &component);
        void handleAnimatedDrawable(const std::shared_ptr<Actor> &actor, const std::shared_ptr<Component> &component);
        void handleText(const std::shared_ptr<Actor> &actor, const std::shared_ptr<Component> &component);
        void handleMusic(const std::shared_ptr<Actor> &actor, const std::shared_ptr<Component> &component);

    private:
        sf::RenderWindow _window;
        sf::Event _event;

        sf::RenderTexture _renderTexture;
        sf::RenderTexture _textRenderTexture;
        sf::Sprite _renderSprite;
        sf::Sprite _textRenderSprite;

        sf::Shader _daltonicShader;
        #endif
    };
}
