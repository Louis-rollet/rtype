#include "bboc/engine/scripting/stem/component/PhysicsComponentStem.hpp"

#include "bboc/engine/subsystem/physics/component/PhysicsComponent.hpp"

namespace BBOC {
    PhysicsComponentStem::PhysicsComponentStem(Luau &context) :
        ComponentStem(context, "PhysicsComponent")
    {
        this->map("getVelocity", &PhysicsComponentStem::getVelocity);
        this->map("setVelocity", &PhysicsComponentStem::setVelocity);
        this->map("getMass", &PhysicsComponentStem::getMass);
        this->map("setMass", &PhysicsComponentStem::setMass);
        this->map("getDrag", &PhysicsComponentStem::getDrag);
        this->map("setDrag", &PhysicsComponentStem::setDrag);
        this->seal();
    }

    void PhysicsComponentStem::__component__() {
        auto values = BBOC_LUAU_STEM_ARGCHECK(PhysicsComponentStem, Vector2d, double, double, bool);

        setComponent<PhysicsComponent>(
            std::get<1>(values), std::get<2>(values), std::get<3>(values), std::get<4>(values)
        );
    }

    int PhysicsComponentStem::getVelocity() {
        BBOC_LUAU_STEM_ARGCHECK(PhysicsComponentStem);
        auto velocity = getComponent<PhysicsComponent>()->getVelocity();

        this->l().createTable(0, 2);
        this->l().pushString("x");
        this->l().pushDouble(velocity.x());
        this->l().setTable(-3);
        this->l().pushString("y");
        this->l().pushDouble(velocity.y());
        this->l().setTable(-3);
        return 1;
    }

    int PhysicsComponentStem::setVelocity() {
        auto values = BBOC_LUAU_STEM_ARGCHECK(PhysicsComponentStem, Vector2d);
        getComponent<PhysicsComponent>()->setVelocity(std::get<1>(values));
        return 0;
    }

    int PhysicsComponentStem::getMass() {
        BBOC_LUAU_STEM_ARGCHECK(PhysicsComponentStem);
        this->l().pushDouble(getComponent<PhysicsComponent>()->getMass());
        return 1;
    }

    int PhysicsComponentStem::setMass() {
        auto values = BBOC_LUAU_STEM_ARGCHECK(PhysicsComponentStem, double);
        getComponent<PhysicsComponent>()->setMass(std::get<1>(values));
        return 0;
    }

    int PhysicsComponentStem::getDrag() {
        BBOC_LUAU_STEM_ARGCHECK(PhysicsComponentStem);
        this->l().pushDouble(getComponent<PhysicsComponent>()->getDrag());
        return 1;
    }

    int PhysicsComponentStem::setDrag() {
        auto values = BBOC_LUAU_STEM_ARGCHECK(PhysicsComponentStem, double);
        getComponent<PhysicsComponent>()->setDrag(std::get<1>(values));
        return 0;
    }
};
