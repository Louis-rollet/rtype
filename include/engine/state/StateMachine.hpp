#pragma once

#include "bboc/engine/state/StateTransition.hpp"
#include "bboc/engine/state/StateBehavior.hpp"

#include <type_traits>

#include <stdexcept>

namespace BBOC {
    template<typename T,
             std::enable_if_t<std::is_enum_v<T>, int> = 0>
    class StateMachine {
        using StateTransitionMap = std::unordered_map<StateTransition<T>, StateTransitionBehavior<T>>;
        using StateBehaviorMap   = std::unordered_map<T, StateBehavior>;

    public:
        template<typename ...Args>
        StateMachine(T state, Args&& ...args) {
            this->setState(state);

            this->initialize(std::forward<Args>(args)...);
        }

    private:
        template<typename ...Args>
        void initialize(T state, StateBehavior behavior, Args&& ...args) {
            this->_behaviors.emplace(state, behavior);

            this->initialize(std::forward<Args>(args)...);
        }

        template<typename ...Args>
        void initialize(StateTransition<T> transition, StateTransitionBehavior<T> behavior, Args&& ...args) {
            this->_transitions.emplace(transition, behavior);

            this->initialize(std::forward<Args>(args)...);
        }

    public:
        T getState() const { return this->_state; }

        void setState(T state) {
            StateTransition<T> transition{this->_state, state};

            if (this->_initialized) {
                const StateTransitionBehavior<T> &transitionBehavior = this->_transitions.at(transition);
                const StateBehavior &stateBehavior = this->_behaviors.at(state);

                if (this->_transition.end)
                    this->_transition.end(transition);
                if (transitionBehavior.begin)
                    transitionBehavior.begin(transition);

                if (stateBehavior.end)
                    stateBehavior.end();

                this->_transition = transition;
            }

            typename StateBehaviorMap::const_iterator it = this->_behaviors.find(state);

            if (it == this->_behaviors.end())
                throw std::runtime_error("Undefined state behavior");

            const StateBehavior &stateBehavior = it->second;

            if (stateBehavior.begin)
                stateBehavior.begin();
            
            this->_state = state;
            this->_initialized = true;
        }

    private:
        bool _initialized{false};

        const StateTransitionBehavior<T> &_transition;
        T _state;

        StateTransitionMap _transitions;
        StateBehaviorMap   _behaviors;
    };
}
