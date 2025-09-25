#include "bboc/game/rtype/enemy/Enemy.hpp"

#include <bboc/engine/state/StateMachine.hpp>

namespace RType {
    class SimpleEnemy : public Enemy {
    public:
        enum class EnemyState {
            SPAWN,
            IDLE,
            MOVE,
            ATTACK,
            DEATH
        };

        SimpleEnemy(int hp = 100) : Enemy(hp), _stateMachine(EnemyState::SPAWN) {}

        void onSpawn() override {
        }

        void onDeath() override {
        }

    private:
        BBOC::StateMachine<EnemyState> _stateMachine;
    };
};