#include "bboc/engine/scripting/stem/component/AnimatedDrawableComponentStem.hpp"

#include "bboc/engine/res/ResourceManager.hpp"
#include "bboc/engine/res/IResource.hpp"

#include "bboc/engine/Engine.hpp"


namespace BBOC {
    AnimatedDrawableComponentStem::AnimatedDrawableComponentStem(Luau &context)
        : ComponentStem(context, "AnimatedDrawableComponent") {
        this->map("getState", &AnimatedDrawableComponentStem::getAnimationState);
        this->map("setState", &AnimatedDrawableComponentStem::setState);
        this->map("getCurrentFrame", &AnimatedDrawableComponentStem::getCurrentFrame);
        this->map("getCurrentFrameIndex", &AnimatedDrawableComponentStem::getcurrentFrameIndex);
        this->map("setRunning", &AnimatedDrawableComponentStem::setRunning);
        this->map("setOrigin", &AnimatedDrawableComponentStem::setOrigin);
        this->map("setCentered", &AnimatedDrawableComponentStem::setCentered);
        this->map("setAnimationState", &AnimatedDrawableComponentStem::setAnimationState);
        this->seal();
    }
    void AnimatedDrawableComponentStem::__component__() {
        auto values = BBOC_LUAU_STEM_ARGCHECK(
            AnimatedDrawableComponentStem, double, AnimatedDrawableList, std::string_view, bool);

        this->setComponent<AnimatedDrawableComponent>(std::get<1>(values), std::get<2>(values), std::string(std::get<3>(values)), std::get<4>(values));
    }

    int AnimatedDrawableComponentStem::getAnimationState() {
        BBOC_LUAU_STEM_ARGCHECK(AnimatedDrawableComponentStem);

        int state = this->getComponent<AnimatedDrawableComponent>()->getAnimationState();

        this->l().pushInteger(state);

        return 1;
    }

    int AnimatedDrawableComponentStem::setAnimationState() {
        auto values = BBOC_LUAU_STEM_ARGCHECK(AnimatedDrawableComponentStem, int); //!size_t

        this->getComponent<AnimatedDrawableComponent>()->setState(std::get<1>(values));
        return 0;
    }

    int AnimatedDrawableComponentStem::setState() {
        auto values = BBOC_LUAU_STEM_ARGCHECK(AnimatedDrawableComponentStem, int); //!size_t

        this->getComponent<AnimatedDrawableComponent>()->setState(std::get<1>(values));
        return 0;
    }

    int AnimatedDrawableComponentStem::setOrigin() {
        auto values = BBOC_LUAU_STEM_ARGCHECK(AnimatedDrawableComponentStem, double, double);

        this->getComponent<AnimatedDrawableComponent>()->setOrigin(Vector2d(std::get<1>(values), std::get<2>(values)));
        return 0;
    }

    int AnimatedDrawableComponentStem::setCentered() {
        auto values = BBOC_LUAU_STEM_ARGCHECK(AnimatedDrawableComponentStem, bool);

        this->getComponent<AnimatedDrawableComponent>()->setCentered(std::get<1>(values));
        return 0;
    }

    int AnimatedDrawableComponentStem::getCurrentFrame() {
        BBOC_LUAU_STEM_ARGCHECK(AnimatedDrawableComponentStem);

        Rectangle2d currentFrame = this->getComponent<AnimatedDrawableComponent>()->getCurrentFrame();

        this->l().createTable(0, 4);

        this->l().pushString("x");
        this->l().pushDouble(currentFrame.x());
        this->l().setTable(-3);
        
        this->l().pushString("y");
        this->l().pushDouble(currentFrame.y());
        this->l().setTable(-3);
        
        this->l().pushString("width");
        this->l().pushDouble(currentFrame.width());
        this->l().setTable(-3);
        
        this->l().pushString("height");
        this->l().pushDouble(currentFrame.height());
        this->l().setTable(-3);
        
        return 1;
    }

    int AnimatedDrawableComponentStem::getcurrentFrameIndex() {
        BBOC_LUAU_STEM_ARGCHECK(AnimatedDrawableComponentStem);

        int index = this->getComponent<AnimatedDrawableComponent>()->getcurrentFrameIndex();

        this->l().pushInteger(index);

        return 1;
    }

    int AnimatedDrawableComponentStem::setRunning() {
        auto values = BBOC_LUAU_STEM_ARGCHECK(AnimatedDrawableComponentStem, bool);

        this->getComponent<AnimatedDrawableComponent>()->setRunning(std::get<1>(values));
        return 0;
    }
}; // namespace BBOC