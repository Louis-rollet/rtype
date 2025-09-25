#pragma once

#include <bboc/engine/game/Game.hpp>

#include <bboc/engine/world/World.hpp>
#include <bboc/engine/util/UID.hpp>

namespace RType {
    class RType;

    class WorldTwo : public BBOC::World {
    public:
        WorldTwo(BBOC::UID id = BBOC::randomUID());
        void initialize() override;
        void updateState(double delta) override;
    private:
        double _delta{0.};
    };
}
