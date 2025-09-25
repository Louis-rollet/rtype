#pragma once

#include "bboc/engine/subsystem/interface/component/DrawableComponent.hpp"
#include "bboc/engine/actor/Actor.hpp"
#include "bboc/engine/math/Vector.hpp"

#include "bboc/engine/res/Resource.hpp"
#include "bboc/game/rtype/Assets.hpp"

#include "bboc/engine/subsystem/network/component/SynchronizedObject.hpp"

#include "bboc/game/rtype/player/dto/LivesDto.hpp"

#if defined(BBOC_CLIENT)
#include <SFML/Graphics.hpp>

#endif

namespace RType {
    class Lives : public BBOC::Actor {
    public:
        Lives(BBOC::UID id = 0);

        void updateState(double delta) override;

        void setLives(int hp) { _hp = hp; }
        int getLives() const { return _hp; }
    private:
        std::weak_ptr<BBOC::DrawableComponent> _lives;
        int _hp = 3;
    };
}
