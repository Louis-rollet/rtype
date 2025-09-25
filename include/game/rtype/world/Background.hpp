#pragma once

#include "bboc/engine/subsystem/interface/component/DrawableComponent.hpp"
#include "bboc/engine/actor/Actor.hpp"

namespace RType {
    class Background : public BBOC::Actor {
    public:
        Background(BBOC::UID id = 0);

        #if defined(BBOC_CLIENT)
        void updateState(double delta) override;
        #endif

    private:
        std::weak_ptr<BBOC::DrawableComponent> _back;
        std::weak_ptr<BBOC::DrawableComponent> _mid;
        std::weak_ptr<BBOC::DrawableComponent> _front;
        float _backspeed = 20.0f;
        float _midspeed = 60.0f;
        float _frontspeed = 80.0f;
    };
}
