#include "bboc/engine/subsystem/interface/component/AnimatedDrawableComponent.hpp"

#include "bboc/engine/math/dto/Rectangle2dDto.hpp"
#include "bboc/engine/actor/Actor.hpp"
#include "bboc/engine/Engine.hpp"

namespace BBOC {
    AnimatedDrawableComponent::AnimatedDrawableComponent(BBOC::UID id) :
        Component(id), _currentFrame(0.), _textureRect(0.)
    {
        this->getState().loop = false;
        this->getState().centered = false;
        this->getState().running = false;
    }

    AnimatedDrawableComponent::AnimatedDrawableComponent(
            double animationsFramesDurations,
            AnimatedDrawableList animations,
            const std::string &resource,
            bool running
    ) : _currentFrame(0.), _textureRect(0.) {
        this->getState().loop = false;
        this->getState().centered = false;
        this->getState().resource = resource;

        std::vector<std::vector<Rectangle2dDto>> animationsDto;
        for (auto &animation: animations) {
            std::vector<Rectangle2dDto> animationDto;
            for (auto &frame: animation) {
                animationDto.push_back(Rectangle2dDto{
                        .x = frame.x(),
                        .y = frame.y(),
                        .width = frame.width(),
                        .height = frame.height()
                });
            }
            animationsDto.push_back(animationDto);
        }

        this->getState().animations = animationsDto;
        this->getState().frameDuration = animationsFramesDurations;
        this->getState().running = running;

        this->initialize();

        this->getState().isLooped.resize(animations.size(), true);
        this->getState().nextAnimationIndex.resize(animations.size(), -1);
    }

    void BBOC::AnimatedDrawableComponent::update(std::shared_ptr<Actor>, double delta) {
        this->getState().delta += delta;

        if (this->getState().delta >= this->getState().frameDuration && this->getState().running) {
            this->getState().delta -= this->getState().frameDuration;
            this->getState().currentFrameIndex = (this->getState().currentFrameIndex + 1) % this->getState().animations[this->getState().currentAnimationIndex].size();

            if (this->getState().currentFrameIndex == 0 && !this->getState().isLooped[this->getState().currentAnimationIndex]) {
                if (this->getState().nextAnimationIndex[this->getState().currentAnimationIndex] != -1) {
                    setState(this->getState().nextAnimationIndex[this->getState().currentAnimationIndex]);
                } else {
                    this->getState().running = false;
                }
            }
        }
    }
    const Rectangle2d &AnimatedDrawableComponent::getCurrentFrame()
    {
        Rectangle2dDto &frame = this->getState().animations[this->getState().currentAnimationIndex][this->getState().currentFrameIndex];
        if (this->_currentFrame.x() != frame.x || this->_currentFrame.y() != frame.y ||
            this->_currentFrame.width() != frame.width || this->_currentFrame.height() != frame.height) {
            this->_currentFrame.x() = frame.x;
            this->_currentFrame.y() = frame.y;
            this->_currentFrame.width() = frame.width;
            this->_currentFrame.height() = frame.height;
        }
        return this->_currentFrame;
    }

    void AnimatedDrawableComponent::setState(size_t animationIndex)
    {
        this->getState().currentAnimationIndex = animationIndex;
        this->getState().currentFrameIndex = 0;
        this->getState().delta = 0.;
    }

    void AnimatedDrawableComponent::initialize()
    {
        if (this->_initialized || this->getState().resource.empty())
            return;

#if defined(BBOC_CLIENT)
        std::shared_ptr<Game> game = engine->getGame();
        IResource &res = game->getResourceManager().get(this->getState().resource);
        this->_texture.loadFromMemory(res.data(), res.size());
        this->_texture.setRepeated(this->getState().loop);

        _textureRect.width() = this->_texture.getSize().x;
        _textureRect.height() = this->_texture.getSize().y;

        this->getState().textureRect.width = this->_texture.getSize().x;
        this->getState().textureRect.height = this->_texture.getSize().y;
#endif

        this->_initialized = true;
    }

    void AnimatedDrawableComponent::setAnimationLoop(size_t animationIndex, bool loop, int nextAnimationIndex) {
        if (animationIndex >= this->getState().animations.size()) return;
        this->getState().isLooped[animationIndex] = loop;
        this->getState().nextAnimationIndex[animationIndex] = loop ? -1 : nextAnimationIndex;
    }
}
