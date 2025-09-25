#include "bboc/engine/scripting/stem/component/TextComponentStem.hpp"

#include "bboc/engine/subsystem/interface/component/TextComponent.hpp"

#include "bboc/engine/res/ResourceManager.hpp"

#include "bboc/engine/Engine.hpp"

namespace BBOC {
    TextComponentStem::TextComponentStem(Luau &context) :
        ComponentStem(context, "TextComponent") {
        #if defined(BBOC_CLIENT)
        this->map("setText", &TextComponentStem::setText);
        this->map("setFont", &TextComponentStem::setFont);
        this->map("setCharacterSize", &TextComponentStem::setCharacterSize);
        this->map("setColor", &TextComponentStem::setColor);
        this->map("setOffsetX", &TextComponentStem::setOffsetX);
        this->map("setOffsetY", &TextComponentStem::setOffsetY);
        this->map("setCentered", &TextComponentStem::setCentered);
        this->map("getText", &TextComponentStem::getText);
        this->map("getCharacterSize", &TextComponentStem::getCharacterSize);
        this->map("getOffsetX", &TextComponentStem::getOffsetX);
        this->map("getOffsetY", &TextComponentStem::getOffsetY);
        this->map("isCentered", &TextComponentStem::isCentered);
        #endif
        this->seal();
    }

    void TextComponentStem::__component__() {
        auto values = BBOC_LUAU_STEM_ARGCHECK(
            TextComponentStem, std::string_view, std::string_view, int, double, double);

        std::string text(std::get<1>(values));
        std::string name(std::get<2>(values));
        this->setComponent<TextComponent>(text, name, std::get<3>(values), std::get<4>(values), std::get<5>(values));
    }


    #if defined(BBOC_CLIENT)
    int TextComponentStem::setText() {
        auto values = BBOC_LUAU_STEM_ARGCHECK(TextComponentStem, std::string_view);

        std::string text(std::get<1>(values));
        this->getComponent<TextComponent>()->setText(text);
        return 0;
    }

    int TextComponentStem::setFont() {
        auto values = BBOC_LUAU_STEM_ARGCHECK(TextComponentStem, std::string_view);

        std::string fontPath(std::string(std::get<1>(values)));
        this->getComponent<TextComponent>()->setFont(fontPath);
        return 0;
    }

    int TextComponentStem::setCharacterSize() {
        auto values = BBOC_LUAU_STEM_ARGCHECK(TextComponentStem, int);

        this->getComponent<TextComponent>()->setCharacterSize(std::get<1>(values));
        return 0;
    }

    int TextComponentStem::setColor() {
        auto values = BBOC_LUAU_STEM_ARGCHECK(TextComponentStem, int, int, int, int);

        this->getComponent<TextComponent>()->setColor(
            std::get<1>(values), std::get<2>(values), std::get<3>(values), std::get<4>(values)
        );
        return 0;
    }

    int TextComponentStem::setOffsetX() {
        auto values = BBOC_LUAU_STEM_ARGCHECK(TextComponentStem, double);

        this->getComponent<TextComponent>()->setOffsetX(std::get<1>(values));
        return 0;
    }

    int TextComponentStem::setOffsetY() {
        auto values = BBOC_LUAU_STEM_ARGCHECK(TextComponentStem, double);

        this->getComponent<TextComponent>()->setOffsetY(std::get<1>(values));
        return 0;
    }

    int TextComponentStem::setCentered() {
        auto values = BBOC_LUAU_STEM_ARGCHECK(TextComponentStem, bool);

        this->getComponent<TextComponent>()->setCentered(std::get<1>(values));
        return 0;
    }

    int TextComponentStem::getText() {
        BBOC_LUAU_STEM_ARGCHECK(TextComponentStem);

        this->l().pushString(this->getComponent<TextComponent>()->getText());
        return 1;
    }

    int TextComponentStem::getCharacterSize() {
        BBOC_LUAU_STEM_ARGCHECK(TextComponentStem);

        this->l().pushInteger(this->getComponent<TextComponent>()->getCharacterSize());
        return 1;
    }

    int TextComponentStem::getOffsetX() {
        BBOC_LUAU_STEM_ARGCHECK(TextComponentStem);

        this->l().pushDouble(this->getComponent<TextComponent>()->getOffsetX());
        return 1;
    }

    int TextComponentStem::getOffsetY() {
        BBOC_LUAU_STEM_ARGCHECK(TextComponentStem);

        this->l().pushDouble(this->getComponent<TextComponent>()->getOffsetY());
        return 1;
    }

    int TextComponentStem::isCentered() {
        BBOC_LUAU_STEM_ARGCHECK(TextComponentStem);

        this->l().pushBoolean(this->getComponent<TextComponent>()->isCentered());
        return 1;
    }
    #endif
}; // namespace BBOC
