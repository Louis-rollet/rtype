#pragma once

#include <bboc/engine/state/StateMachine.hpp>

#include <bboc/engine/actor/Actor.hpp>

namespace RType {
    class Enemy : public BBOC::Actor {
    public:
        Enemy(int hp);

        int getHP() const { return this->_hp; }

        virtual void onSpawn() = 0;
        virtual void onDeath() = 0;

    private:
        int _hp;
    };
};
