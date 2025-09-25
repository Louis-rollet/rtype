#include "bboc/engine/scripting/stem/component/CollisionBoxComponentStem.hpp"
#include "bboc/engine/subsystem/physics/component/CollisionBoxComponent.hpp"

namespace BBOC {
    CollisionBoxComponentStem::CollisionBoxComponentStem(Luau &context) :
        ComponentStem(context, "CollisionBoxComponent") {
        this->map("getRectangle", &CollisionBoxComponentStem::getRectangle);
        this->map("setRectangle", &CollisionBoxComponentStem::setRectangle);
        this->map("getOffset", &CollisionBoxComponentStem::getOffset);
        this->map("setOffset", &CollisionBoxComponentStem::setOffset);
        this->seal();
    }

    void CollisionBoxComponentStem::__component__() {
        auto values = BBOC_LUAU_STEM_ARGCHECK(CollisionBoxComponentStem, Rectangle2d, Vector2d);

        Rectangle2d rect = std::get<1>(values);
        Vector2d offset = std::get<2>(values);

        this->setComponent<CollisionBoxComponent>(rect, offset);
    }

    int CollisionBoxComponentStem::getRectangle() {
        BBOC_LUAU_STEM_ARGCHECK(CollisionBoxComponentStem);

        auto component = this->getComponent<CollisionBoxComponent>();
        Rectangle2d rectangle = component->getRectangle();

        this->l().createTable(0, 4);

        this->l().pushString("x");
        this->l().pushDouble(rectangle.x());
        this->l().setTable(-3);
        
        this->l().pushString("y");
        this->l().pushDouble(rectangle.y());
        this->l().setTable(-3);
        
        this->l().pushString("width");
        this->l().pushDouble(rectangle.width());
        this->l().setTable(-3);
        
        this->l().pushString("height");
        this->l().pushDouble(rectangle.height());
        this->l().setTable(-3);
        
        return 1;
    }

    int CollisionBoxComponentStem::setRectangle() {
        auto values = BBOC_LUAU_STEM_ARGCHECK(CollisionBoxComponentStem, Rectangle2d);

        auto component = this->getComponent<CollisionBoxComponent>();
        component->setRectangle(std::get<1>(values));
        return 0;
    }

    int CollisionBoxComponentStem::getOffset() {
        BBOC_LUAU_STEM_ARGCHECK(CollisionBoxComponentStem);

        auto component = this->getComponent<CollisionBoxComponent>();
        Vector2d offset = component->getOffset();

        this->l().createTable(0, 2);
        this->l().pushString("x");
        this->l().pushDouble(offset.x());
        this->l().setTable(-3);
        this->l().pushString("y");
        this->l().pushDouble(offset.y());
        this->l().setTable(-3);
        return 1;
    }

    int CollisionBoxComponentStem::setOffset() {
        auto values = BBOC_LUAU_STEM_ARGCHECK(CollisionBoxComponentStem, Vector2d);

        auto component = this->getComponent<CollisionBoxComponent>();
        component->setOffset(std::get<1>(values));
        return 0;
    }
};
