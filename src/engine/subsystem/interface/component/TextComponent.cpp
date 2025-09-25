#include "bboc/engine/subsystem/interface/component/TextComponent.hpp"
#include "bboc/engine/Engine.hpp"

namespace BBOC
{
    TextComponent::TextComponent(BBOC::UID id) : Component(id)
    {
        this->getState().text = "";
        this->getState().font = "";
        this->getState().characterSize = 30;
        this->getState().offsetX = 0;
        this->getState().offsetY = 0;
        this->getState().color = {255, 255, 255, 255};
        this->getState().centered = false;
    }

    TextComponent::TextComponent(const std::string &text, const std::string &resource,
                               unsigned int characterSize, double offsetX, double offsetY)
    {
        this->getState().text = text;
        this->getState().font = resource;
        this->getState().characterSize = characterSize;
        this->getState().offsetX = offsetX;
        this->getState().offsetY = offsetY;
        this->getState().color = {255, 255, 255, 255};
        this->getState().centered = false;

        initialize();
    }

    void TextComponent::update(std::shared_ptr<Actor>, double)
    {
        this->initialize();
#if defined(BBOC_CLIENT)
        this->_text.setPosition(this->getState().offsetX, this->getState().offsetY);
        if (this->_text.getString() != this->getState().text) {
            this->_text.setString(this->getState().text);
        }

        if (this->_text.getCharacterSize() != this->getState().characterSize) {
            this->_text.setCharacterSize(this->getState().characterSize);
        }

        sf::Color color(this->getState().color[0],
                        this->getState().color[1],
                        this->getState().color[2],
                        this->getState().color[3]);

        if (this->_text.getFillColor() != color) {
            this->_text.setFillColor(color);
        }
#endif
    }

    void TextComponent::setFont(const std::string &font)
    {
        this->getState().font = font;
#if defined(BBOC_CLIENT)
        IResource &res = engine->getGame()->getResourceManager().get(this->getState().font);
        this->_font.loadFromMemory(res.data(), res.size());
        this->_text.setFont(_font);
#endif
    }

    void TextComponent::setColor(std::uint8_t red, std::uint8_t green, std::uint8_t blue, std::uint8_t alpha)
    {
        this->getState().color = {red, green, blue, alpha};

#if defined(BBOC_CLIENT)
        sf::Color color(red, green, blue, alpha);
        this->_text.setFillColor(color);
#endif
    }

    void TextComponent::initialize()
    {
        if (this->_initialized || this->getState().font.empty())
            return;

#if defined(BBOC_CLIENT)
        IResource &res = engine->getGame()->getResourceManager().get(this->getState().font);
        this->_font.loadFromMemory(res.data(), res.size());
        this->_text.setFont(_font);
        this->_text.setCharacterSize(this->getState().characterSize);
        this->_text.setFillColor(sf::Color(this->getState().color[0],
                                           this->getState().color[1],
                                           this->getState().color[2],
                                           this->getState().color[3]));
        this->_text.setString(this->getState().text);
#endif
        this->_initialized = true;
    }
}
