#pragma once

#include "bboc/engine/scripting/stem/impl/component/ComponentStem.hpp"

namespace BBOC {
    class DrawableComponentStem : public ComponentStem<DrawableComponentStem> {
    public:
        DrawableComponentStem(Luau &context);

    private:
        void __component__() override;

        #if defined(BBOC_CLIENT)
        int setOffsetX();
        int setOffsetY();
        int setRotation();
        int setLoop();
        int setCentered();
        int setOrigin();

        int getOffsetX();
        int getOffsetY();
        int getRotation();
        int isLoop();
        int isCentered();
        int getOrigin();
        #endif
    };
}; // namespace BBOC
