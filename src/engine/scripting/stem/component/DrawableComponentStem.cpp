#include "bboc/engine/scripting/stem/component/DrawableComponentStem.hpp"

#include "bboc/engine/subsystem/interface/component/DrawableComponent.hpp"

#include "bboc/engine/res/ResourceManager.hpp"
#include "bboc/engine/res/IResource.hpp"

#include "bboc/engine/Engine.hpp"

namespace BBOC {
    DrawableComponentStem::DrawableComponentStem(Luau &context) :
        ComponentStem(context, "DrawableComponent") {
        #if defined(BBOC_CLIENT)
        this->map("setOffsetX", &DrawableComponentStem::setOffsetX);
        this->map("setOffsetY", &DrawableComponentStem::setOffsetY);
        this->map("setRotation", &DrawableComponentStem::setRotation);
        this->map("setLoop", &DrawableComponentStem::setLoop);
        this->map("setCentered", &DrawableComponentStem::setCentered);
        this->map("setOrigin", &DrawableComponentStem::setOrigin);
        this->map("getOffsetX", &DrawableComponentStem::getOffsetX);
        this->map("getOffsetY", &DrawableComponentStem::getOffsetY);
        this->map("getRotation", &DrawableComponentStem::getRotation);
        this->map("isLoop", &DrawableComponentStem::isLoop);
        this->map("isCentered", &DrawableComponentStem::isCentered);
        this->map("getOrigin", &DrawableComponentStem::getOrigin);
        #endif
        this->seal();
    }

    void DrawableComponentStem::__component__() {
        auto values = BBOC_LUAU_STEM_ARGCHECK(
            DrawableComponentStem, std::string_view, bool, bool);

        std::string name = std::string(std::get<1>(values));
        this->setComponent<DrawableComponent>(name, std::get<2>(values), std::get<3>(values));
    }

    #if defined(BBOC_CLIENT)
    int DrawableComponentStem::setOffsetX() {
        auto values = BBOC_LUAU_STEM_ARGCHECK(DrawableComponentStem, double);

        this->getComponent<DrawableComponent>()->setOffsetX(std::get<1>(values));
        return 0;
    }

    int DrawableComponentStem::setOffsetY() {
        auto values = BBOC_LUAU_STEM_ARGCHECK(DrawableComponentStem, double);

        this->getComponent<DrawableComponent>()->setOffsetY(std::get<1>(values));
        return 0;
    }

    int DrawableComponentStem::setRotation() {
        auto values = BBOC_LUAU_STEM_ARGCHECK(DrawableComponentStem, double);

        this->getComponent<DrawableComponent>()->setRotation(std::get<1>(values));
        return 0;
    }

    int DrawableComponentStem::setLoop() {
        auto values = BBOC_LUAU_STEM_ARGCHECK(DrawableComponentStem, bool);

        this->getComponent<DrawableComponent>()->setLoop(std::get<1>(values));
        return 0;
    }

    int DrawableComponentStem::setCentered() {
        auto values = BBOC_LUAU_STEM_ARGCHECK(DrawableComponentStem, bool);

        this->getComponent<DrawableComponent>()->setCentered(std::get<1>(values));
        return 0;
    }

    int DrawableComponentStem::setOrigin() {
        auto values = BBOC_LUAU_STEM_ARGCHECK(DrawableComponentStem, Vector2d);

        this->getComponent<DrawableComponent>()->setOrigin(std::get<1>(values));
        return 0;
    }

    int DrawableComponentStem::getOffsetX() {
        BBOC_LUAU_STEM_ARGCHECK(DrawableComponentStem);

        this->l().pushDouble(this->getComponent<DrawableComponent>()->getOffsetX());
        return 1;
    }

    int DrawableComponentStem::getOffsetY() {
        BBOC_LUAU_STEM_ARGCHECK(DrawableComponentStem);

        this->l().pushDouble(this->getComponent<DrawableComponent>()->getOffsetY());
        return 1;
    }

    int DrawableComponentStem::getRotation() {
        BBOC_LUAU_STEM_ARGCHECK(DrawableComponentStem);

        this->l().pushDouble(this->getComponent<DrawableComponent>()->getRotation());
        return 1;
    }

    int DrawableComponentStem::isLoop() {
        BBOC_LUAU_STEM_ARGCHECK(DrawableComponentStem);

        this->l().pushBoolean(this->getComponent<DrawableComponent>()->isLoop());
        return 1;
    }

    int DrawableComponentStem::isCentered() {
        BBOC_LUAU_STEM_ARGCHECK(DrawableComponentStem);

        this->l().pushBoolean(this->getComponent<DrawableComponent>()->isCentered());
        return 1;
    }

    int DrawableComponentStem::getOrigin() {
        BBOC_LUAU_STEM_ARGCHECK(DrawableComponentStem);

        Vector2d origin = this->getComponent<DrawableComponent>()->getOrigin();
        this->l().createTable(0, 2);
        this->l().pushString("x");
        this->l().pushDouble(origin.x());
        this->l().setTable(-3);
        this->l().pushString("y");
        this->l().pushDouble(origin.y());
        this->l().setTable(-3);
        return 1;
    }
    #endif
}; // namespace BBOC
