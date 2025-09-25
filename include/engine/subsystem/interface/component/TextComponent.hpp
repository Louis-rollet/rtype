#pragma once

#include "bboc/engine/component/Component.hpp"
#include "bboc/engine/res/Resource.hpp"
#include "bboc/engine/math/Vector.hpp"

#include "bboc/engine/subsystem/network/component/SynchronizedObject.hpp"
#include "bboc/engine/subsystem/interface/component/dto/TextDto.hpp"

#include <string>

#if defined(BBOC_CLIENT)
#include <SFML/Graphics/Font.hpp>
#include <SFML/Graphics/Text.hpp>
#endif

namespace BBOC {
    class TextComponent : public Component, public SynchronizedObject<TextDto> {
    public:
        TextComponent(UID id = randomUID());
        TextComponent(
                const std::string &text,
                const std::string &resource,
                unsigned int characterSize = 30,
                double offsetX = 0,
                double offsetY = 0
        );

        void update(std::shared_ptr<Actor> actor, double delta) override;

        void setText(const std::string &text) { this->getState().text = text; }
        void setFont(const std::string &font);
        void setCharacterSize(unsigned int size) { this->getState().characterSize = size; }
        void setColor(std::uint8_t red, std::uint8_t green, std::uint8_t blue, std::uint8_t alpha = 255);
        void setOffsetX(double x) { this->getState().offsetX = x; }
        void setOffsetY(double y) { this->getState().offsetY = y; }
        void setCentered(bool centered) { this->getState().centered = centered; }

        std::string getText() const { return this->getState().text; }
        unsigned int getCharacterSize() const { return this->getState().characterSize; }
        std::array<std::uint8_t, 4> getColor() const { return this->getState().color; }
        double getOffsetX() const { return this->getState().offsetX; }
        double getOffsetY() const { return this->getState().offsetY; }
        bool isCentered() const { return this->getState().centered; }

#if defined(BBOC_CLIENT)
        sf::Text getDrawableText() const { return this->_text; }
#endif

    private:
        bool _initialized = false;

        void initialize();

#if defined(BBOC_CLIENT)
        sf::Text _text;
        sf::Font _font;
#endif
    };
}
