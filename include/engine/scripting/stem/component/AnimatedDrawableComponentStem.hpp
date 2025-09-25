#pragma once

#include "bboc/engine/scripting/stem/impl/component/ComponentStem.hpp"

#include "bboc/engine/subsystem/interface/component/AnimatedDrawableComponent.hpp"


namespace BBOC {
    class AnimatedDrawableComponentStem : public ComponentStem<AnimatedDrawableComponentStem> {
    public:
        AnimatedDrawableComponentStem(Luau &context);

        void __component__();

        int getAnimationState();

        int setAnimationState();

        int setState();

        int setOrigin();

        int setCentered();

        int getCurrentFrame();

        int getcurrentFrameIndex();

        int setRunning();

    private:
    };
}; // namespace BBOC