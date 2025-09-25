#pragma once

#include "bboc/engine/scripting/stem/impl/component/ComponentStem.hpp"

namespace BBOC {
    class CollisionBoxComponentStem : public ComponentStem<CollisionBoxComponentStem> {
    public:
        CollisionBoxComponentStem(Luau &context);

    private:
        void __component__() override;

        int getRectangle();
        int setRectangle();

        int getOffset();
        int setOffset();
    };
};
