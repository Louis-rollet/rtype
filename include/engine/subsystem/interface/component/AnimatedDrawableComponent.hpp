#pragma once

#include "bboc/engine/subsystem/network/component/SynchronizedObject.hpp"

#include "bboc/engine/subsystem/interface/component/dto/AnimatedDrawableDto.hpp"
#include "bboc/engine/subsystem/interface/component/DrawableComponent.hpp"

#include "bboc/engine/math/Rectangle.hpp"

#include "bboc/engine/res/IResource.hpp"

#include "bboc/engine/scripting/LuauArgChecker.hpp"

#if defined(BBOC_CLIENT)
#include <SFML/Graphics/Texture.hpp>
#include <SFML/Graphics/Sprite.hpp>
#endif

#include <vector>

namespace BBOC {
    using AnimatedDrawableList = std::vector<std::vector<Rectangle2d>>;

    class AnimatedDrawableComponent : public SynchronizedObject<AnimatedDrawableDto>, public Component {
    public:
        AnimatedDrawableComponent(UID id = randomUID());
        AnimatedDrawableComponent(
            double animationsFramesDurations,
            AnimatedDrawableList animations,
            const std::string &resource,
            bool running = true
        );

        void update(std::shared_ptr<Actor> actor, double delta) override;

        void setState(size_t animationIndex);
        int getAnimationState() { return this->getState().currentAnimationIndex; }

        const Rectangle2d & getCurrentFrame();

        void setRunning(bool running) { this->getState().running = running; }
        void setAnimationFramesDurations(double duration) { this->getState().frameDuration = duration; }
        void setOffsetX(double x) { this->getState().offsetX = x; }
        void setOffsetY(double y) { this->getState().offsetY = y; }
        void setRotation(double rotation) { this->getState().rotation = rotation; }
        void setLoop(bool loop) { this->getState().loop = loop; }
        void setAnimationLoop(size_t animationIndex, bool loop, int nextAnimationIndex = -1);
        void setCentered(bool centered) { this->getState().centered = centered; }
        void setOrigin(const Vector2d &origin) {
            this->_origin = origin;

            this->getState().origin.x = origin.x();
            this->getState().origin.y = origin.y();
        }

        double getAnimationFramesDurations() const { return this->getState().frameDuration; }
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

        int getcurrentFrameIndex() const { return this->getState().currentFrameIndex; }

#if defined(BBOC_CLIENT)
        const sf::Texture& getTexture() {
            if (!_initialized) {
                initialize();
            }

            return this->_texture;
        }
#endif

        const Rectangle2i & getTextureRect() {
#ifdef BBOC_CLIENT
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
#endif

            return this->_textureRect;
        }

    private:
        void initialize();

    private:
        Rectangle2d _currentFrame;
        bool _initialized = false;
        Rectangle2i _textureRect;
        Vector2d _origin;

#if defined(BBOC_CLIENT)
        sf::Texture _texture;
#endif
    };

    namespace Detail {
        template<>
        struct LuauTypeCheckerModel<AnimatedDrawableList> {
            static constexpr std::string name() { return "AnimatedDrawableList"; }
            
            static bool checkType(Luau &luau, int argIndex) { 
                if (!luau.isTable(argIndex)) {
                    std::cout << "Argument is not a table." << std::endl;
                    return false;
                }

                int size = luau.length(argIndex);

                for (int i = 1; i <= size; i++) {
                    luau.pushInteger(i);
                    luau.getTable(argIndex);
                    if (!luau.isTable(-1)) {
                        std::cout << "Inner element is not a table at index: " << i << std::endl;
                        luau.pop(1);
                        return false;
                    }
                    int innerSize = luau.length(-1);
                    for (int j = 1; j <= innerSize; j++) {
                        luau.pushInteger(j);
                        luau.getTable(-2);
                        if (!LuauTypeCheckerModel<Rectangle2d>::checkType(luau, -1)) {
                            std::cout << "Failed to check type for Rectangle2d at index: " << j << std::endl;
                            luau.pop(2);
                            return false;
                        }
                        luau.pop(1);
                    }
                    luau.pop(1);
                }

                return true;
            }

            static AnimatedDrawableList getValue(Luau &luau, int argIndex) {
                AnimatedDrawableList rec;
                std::vector<Rectangle2d> vec;

                luau.pushNil();
                while (luau.next(argIndex)) {
                    luau.pushNil();
                    while (luau.next(-2)) {
                        if (!LuauTypeCheckerModel<Rectangle2d>::checkType(luau, -1)) {
                            luau.error("Failed to check type for Rectangle2d.");
                            return rec;
                        }
                        vec.push_back(LuauTypeCheckerModel<Rectangle2d>::getValue(luau, -1));
                        luau.pop(1);
                    }
                    luau.pop(1);
                    rec.push_back(vec);
                    vec.clear();
                }
                return rec;
            }
        };
    };
}