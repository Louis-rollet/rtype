#pragma

#include <bboc/engine/component/Component.hpp>

#include <bboc/engine/subsystem/interface/component/AnimatedDrawableComponent.hpp>

#include <bboc/engine/subsystem/physics/component/PhysicsComponent.hpp>

namespace RType {
    class Drawable : public BBOC::AnimatedDrawableComponent {
    public:
        Drawable(double frames_duration, std::vector<BBOC::Rectangle2d> frames, std::string path)
            : BBOC::AnimatedDrawableComponent(frames_duration, frames, path)
        {}
    };
}
