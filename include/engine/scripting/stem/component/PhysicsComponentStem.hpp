#pragma once

#include "bboc/engine/scripting/stem/impl/component/ComponentStem.hpp"

namespace BBOC {
    class PhysicsComponentStem : public ComponentStem<PhysicsComponentStem> {
    public:
        PhysicsComponentStem(Luau &context);

    private:
        void __component__() override;

        int getVelocity();
        int setVelocity();
        int getMass();
        int setMass();
        int getDrag();
        int setDrag();
    };
};
