#pragma once

#include "bboc/engine/subsystem/physics/component/PhysicsComponent.hpp"

#include "bboc/engine/subsystem/Subsystem.hpp"

#include "bboc/engine/actor/Actor.hpp"

#include "bboc/engine/component/Component.hpp"


#include "bboc/engine/math/Vector.hpp"
#include "bboc/engine/math/Rectangle.hpp"

#include "bboc/engine/Engine.hpp"

namespace BBOC {
    class PhysicsSubsystem : public Subsystem {
    public:
        PhysicsSubsystem();


    public:
        void preUpdate() override {};
        void postUpdate(double) override;
    private:
        bool checkCollision(Rectangle2d &rect1, Vector2d &pos1, double rot1, Vector2d &offset1, double scale1,
            Rectangle2d &rect2, Vector2d &pos2, double rot2, Vector2d &offset2, double scale2);
    };
}
