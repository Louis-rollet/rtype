#include "bboc/engine/subsystem/interface/InterfaceSubsystem.hpp"
#include "bboc/engine/subsystem/interface/event/InterfaceKeyReleaseEvent.hpp"
#include "bboc/engine/subsystem/interface/event/InterfaceKeyPressEvent.hpp"
#include "bboc/engine/subsystem/interface/event/InterfaceJoystickMoveEvent.hpp"
#include "bboc/engine/subsystem/interface/event/InterfaceCloseEvent.hpp"

#include "bboc/engine/Engine.hpp"

namespace BBOC {
    #if defined(BBOC_CLIENT)
    BBOC_RESOURCE(InterfaceSubsystem, DALTONISM_SHADER, "engine/shaders/daltonism.glsl");
    #endif

    InterfaceSubsystem::InterfaceSubsystem() :
        Subsystem("interface") {
        #if defined(BBOC_CLIENT)
        watchComponents<DrawableComponent>(&InterfaceSubsystem::handleDrawable);
        watchComponents<AnimatedDrawableComponent>(&InterfaceSubsystem::handleAnimatedDrawable);
        watchComponents<TextComponent>(&InterfaceSubsystem::handleText);

        _window.create(sf::VideoMode(WIDTH, HEIGHT), "BBOC Engine");
        _window.setKeyRepeatEnabled(false);
        
        _renderTexture.create(WIDTH / SCALING, HEIGHT / SCALING);
        _renderSprite.setTexture(_renderTexture.getTexture());
        _renderSprite.setScale(SCALING, SCALING);
        _renderSprite.setPosition(0, 0);

        _textRenderTexture.create(WIDTH, HEIGHT);
        _textRenderSprite.setTexture(_textRenderTexture.getTexture());
        _textRenderSprite.setPosition(0, 0);

        static std::string shaderCode(static_cast<const char*>(DALTONISM_SHADER.data()), DALTONISM_SHADER.size());

        if (!_daltonicShader.loadFromMemory(shaderCode, sf::Shader::Fragment)) {
            // SPDLOG_TRACE("Failed to load shader");
            BBOC::engine->getArguments().daltonismMode = DaltonismMode::NONE;
            return;
        }
        #endif
    }

    #if defined(BBOC_CLIENT)
    void InterfaceSubsystem::preUpdate() {
        while (_window.pollEvent(_event))
            handleNativeEvent(_event);

        // SPDLOG_TRACE("Pre-update SFML");

        _window.clear();
        _renderTexture.clear();
        _textRenderTexture.clear(sf::Color(0, 0, 0, 0));
    }

    void InterfaceSubsystem::postUpdate([[maybe_unused]] double delta) {
        // Display the main render texture
        _renderTexture.display();
        if (BBOC::engine->getArguments().daltonismMode == DaltonismMode::NONE) {
            _window.draw(_renderSprite);
        } else {
            applyDaltonismShader();
        }

        // Display the text render texture
        _textRenderTexture.display();
        _window.draw(_textRenderSprite);

        // Present the final frame
        _window.display();
        // SPDLOG_TRACE("");
    }

    void InterfaceSubsystem::applyDaltonismShader() {
        switch (BBOC::engine->getArguments().daltonismMode) {
            case DaltonismMode::PROTANOPIA:
                _daltonicShader.setUniform("mode", 1);
                break;
            case DaltonismMode::DEUTERANOPIA:
                _daltonicShader.setUniform("mode", 2);
                break;
            case DaltonismMode::TRITANOPIA:
                _daltonicShader.setUniform("mode", 3);
                break;
            case DaltonismMode::ACHROMATOPSIA:
                _daltonicShader.setUniform("mode", 4);
                break;
            default:
                break;
        }

        _daltonicShader.setUniform("texture", _renderTexture.getTexture());

        // Apply the shader to the main sprite
        sf::RenderStates states;
        states.shader = &_daltonicShader;
        _window.draw(_renderSprite, states);
    }

    void InterfaceSubsystem::handleNativeEvent(sf::Event &event) {
        switch (event.type) {
            case sf::Event::KeyPressed:
                getEventBus().emit<InterfaceKeyPressEvent>(event.key.code);
                break;

            case sf::Event::KeyReleased:
                getEventBus().emit<InterfaceKeyReleaseEvent>(event.key.code);
                break;

            case sf::Event::JoystickMoved:
                // SPDLOG_TRACE("Joystick moved: {}", event.joystickMove.position);
                getEventBus().emit<InterfaceJoystickMoveEvent>(event.joystickMove.joystickId, event.joystickMove.axis, event.joystickMove.position);
                break;

            case sf::Event::JoystickButtonPressed:
                getEventBus().emit<InterfaceKeyPressEvent>(event.joystickButton.button + 1000);
                break;

            case sf::Event::JoystickButtonReleased:
                getEventBus().emit<InterfaceKeyReleaseEvent>(event.joystickButton.button + 1000);
                break;

            case sf::Event::Closed:
                getEventBus().emit<InterfaceCloseEvent>();
                _window.close();
                BBOC::engine->stop();
                break;

            default:
                break;
        }
    }

    void InterfaceSubsystem::handleDrawable(const std::shared_ptr<Actor> &actor, const std::shared_ptr<Component> &component) {
        const std::shared_ptr<DrawableComponent> drawableComponent = std::dynamic_pointer_cast<DrawableComponent>(component);
        const sf::Texture &texture = drawableComponent->getTexture();

        BBOC::Camera &camera = BBOC::engine->getGame()->getActiveWorld().lock()->getCamera();
        BBOC::Vector2d vec = actor->getCameraPosition(camera);

        sf::Sprite sprite(texture);
        sf::Vector2f position(vec.x(), vec.y());

        if (drawableComponent->isCentered())
            sprite.setOrigin(texture.getSize().x / 2., texture.getSize().y / 2.);
        else
            sprite.setOrigin(drawableComponent->getOrigin().x(), drawableComponent->getOrigin().y());
        Rectangle2i textureRect = drawableComponent->getTextureRect();
        sf::IntRect rect(textureRect.x(), textureRect.y(), textureRect.width(), textureRect.height());
        sprite.setTextureRect(rect);
        sprite.setPosition(position);
        sprite.setScale(actor->getScale().x(), actor->getScale().y());
        sprite.setRotation(actor->getRotation() + drawableComponent->getRotation());

        _renderTexture.draw(sprite);

        // SPDLOG_TRACE("Drawable put on the screen ({})", fmt::ptr(actor.get()));
    }

    void InterfaceSubsystem::handleAnimatedDrawable(const std::shared_ptr<Actor> &actor, const std::shared_ptr<Component> &component) {
        const std::shared_ptr<AnimatedDrawableComponent> drawableComponent =
                std::dynamic_pointer_cast<AnimatedDrawableComponent>(component);
        const sf::Texture texture = drawableComponent->getTexture();

        BBOC::Camera &camera = BBOC::engine->getGame()->getActiveWorld().lock()->getCamera();
        BBOC::Vector2d rawPosition = actor->getCameraPosition(camera);

        sf::Sprite sprite(texture);
        sf::Vector2f position(rawPosition.x(), rawPosition.y());

        Vector2d offset = Vector2d(drawableComponent->getOffsetX(), drawableComponent->getOffsetY());

        position.x += offset.x();
        position.y += offset.y();
        sprite.setPosition(position);

        if (drawableComponent->isCentered())
            sprite.setOrigin(texture.getSize().x / 2., texture.getSize().y / 2.);
        else
            sprite.setOrigin(drawableComponent->getOrigin().x(), drawableComponent->getOrigin().y());

        sprite.setScale(actor->getScale().x(), actor->getScale().y());
        sprite.setRotation(actor->getRotation());

        const Rectangle2d &frame = drawableComponent->getCurrentFrame();

        if (frame.width() == 0 || frame.height() == 0)
            return;

        sf::IntRect rect(frame.x(), frame.y(), frame.width(), frame.height());

        sprite.setTextureRect(rect);

        _renderTexture.draw(sprite);
        
        // SPDLOG_TRACE("Animated drawable put on the screen ({})", fmt::ptr(actor.get()));
    }

    void InterfaceSubsystem::handleText(const std::shared_ptr<Actor> &actor, const std::shared_ptr<Component> &component) {
        const std::shared_ptr<TextComponent> textComponent = std::dynamic_pointer_cast<TextComponent>(component);
        const sf::Text &text = textComponent->getDrawableText();

        BBOC::Camera &camera = BBOC::engine->getGame()->getActiveWorld().lock()->getCamera();
        BBOC::Vector2d vec = actor->getCameraPosition(camera);

        // Scale coordinates to match the unscaled text render texture
        sf::Vector2f position((vec.x() + textComponent->getOffsetX()) * SCALING, 
                            (vec.y() + textComponent->getOffsetY()) * SCALING);

        sf::Text drawableText = text;
        drawableText.setPosition(position);

        if (textComponent->isCentered()) {
            sf::FloatRect bounds = drawableText.getLocalBounds();
            drawableText.setOrigin(bounds.width / 2.f, bounds.height / 2.f);
        }

        _textRenderTexture.draw(drawableText);
    }
    #endif
}
