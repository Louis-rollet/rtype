#pragma once

#include "bboc/engine/scripting/stem/impl/component/ComponentStem.hpp"

namespace BBOC {
    class TextComponentStem : public ComponentStem<TextComponentStem> {
    public:
        TextComponentStem(Luau &context);

    private:
        void __component__() override;

        #if defined(BBOC_CLIENT)
        int setText();
        int setFont();
        int setCharacterSize();
        int setColor();
        int setOffsetX();
        int setOffsetY();
        int setCentered();

        int getText();
        int getCharacterSize();
        int getOffsetX();
        int getOffsetY();
        int isCentered();
        #endif
    };
}; // namespace BBOC
