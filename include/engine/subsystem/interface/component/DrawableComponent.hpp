#pragma once

#include "bboc/engine/component/Component.hpp"
#include "bboc/engine/res/Resource.hpp"
#include "bboc/engine/math/Vector.hpp"
#include "bboc/engine/math/Rectangle.hpp"
#include "bboc/engine/Engine.hpp"

#include "bboc/engine/subsystem/interface/component/dto/DrawableDto.hpp"
#include "bboc/engine/subsystem/network/component/SynchronizedObject.hpp"

#if defined(BBOC_CLIENT)
#include <SFML/Graphics/Texture.hpp>
#include <SFML/Graphics/Sprite.hpp>
#endif

namespace BBOC {
    class DrawableComponent : public Component, public SynchronizedObject<DrawableDto> {
    public:
        DrawableComponent(UID id);
        DrawableComponent(const std::string &resource, bool isRepeated = false, bool isCentered = false);

        void update(std::shared_ptr<Actor> actor, double delta) override;

        void setOffsetX(double x) { this->getState().offsetX = x; }
        void setOffsetY(double y) { this->getState().offsetY = y; }
        void setRotation(double rotation) { this->getState().rotation = rotation; }
        void setLoop(bool loop) { this->getState().loop = loop; }
        void setCentered(bool centered) { this->getState().centered = centered; }
        void setOrigin(const Vector2d &origin) {
            this->_origin = origin;

            this->getState().origin.x = origin.x();
            this->getState().origin.y = origin.y();
        }

        double getOffsetX() const { return this->getState().offsetX; }
        double getOffsetY() const { return this->getState().offsetY; }
        double getRotation() const { return this->getState().rotation; }
        bool isLoop() const { return this->getState().loop; }
        bool isCentered() const { return this->getState().centered; }
        const Vector2d& getOrigin() {
            if (this->getState().origin.x != _origin.x() || this->getState().origin.y != _origin.y()) {
                _origin.x() = this->getState().origin.x;
                _origin.y() = this->getState().origin.y;
            }

            return this->_origin;
        }

#if defined(BBOC_CLIENT)
        const sf::Texture& getTexture() {
            if (!_initialized) {
                initialize();
            }

            return this->_texture;
        }
#endif

        const Rectangle2i & getTextureRect() {
            if ((this->getState().offsetX != _textureRect.x() ||
                this->getState().offsetY != _textureRect.y() ||
                this->getState().textureRect.width != _textureRect.width() ||
                this->getState().textureRect.height !=_textureRect.height()) &&
                this->getState().textureRect.width != 0 &&
                this->getState().textureRect.height != 0) {
                _textureRect.x() = this->getState().offsetX;
                _textureRect.y() = this->getState().offsetY;
                _textureRect.width() = this->getState().textureRect.width;
                _textureRect.height() = this->getState().textureRect.height;
            }

            return this->_textureRect;
        }

    private:
        void initialize();

    private:
        bool _initialized = false;

        Rectangle2i _textureRect;
        Vector2d _origin;

#ifdef BBOC_CLIENT
        sf::Texture _texture;
#endif
    };
}
