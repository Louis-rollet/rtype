#pragma once

#include "bboc/engine/game/Game.hpp"
#include "bboc/engine/util/Arguments.hpp"

#include "bboc/engine/subsystem/SubsystemManager.hpp"
#include "bboc/engine/util/Factory.hpp"

#include "bboc/engine/event/EventBus.hpp"

#include "bboc/engine/util/Singleton.hpp"
#include "bboc/engine/util/Clock.hpp"

#include <memory>
#include <chrono>
#include <thread>

namespace BBOC {
    class Engine {
        using TimePoint    = std::chrono::time_point<std::chrono::steady_clock>;
        using TimeDuration = std::chrono::duration<double>;

        friend void Actor::update(double);
        friend void World::update(double);
    
    private:
        // Frequency at which the subsystem should run at in normal situations
        static constexpr int DEFAULT_FREQUENCY = 60;

    public:
        Engine();

    private:
        void initialize();
        bool handleArgs(int argc, char *argv[]);

    public:
        template<typename T>
        std::shared_ptr<T> getSubsystem() {
            return this->_subsystemManager.get<T>();
        }

        SubsystemManager & getSubsystemManager() { return this->_subsystemManager; }

    public:
        EventBus & getEventBus() { return this->_eventBus; }
        const EventBus & getEventBus() const { return this->_eventBus; }

        ActorFactory & getActorFactory() { return this->_actorFactory; }
        const ActorFactory & getActorFactory() const { return this->_actorFactory; }

        WorldFactory & getWorldFactory() { return this->_worldFactory; }
        const WorldFactory & getWorldFactory() const { return this->_worldFactory; }

        ComponentFactory & getComponentFactory() { return this->_componentFactory; }
        const ComponentFactory & getComponentFactory() const { return this->_componentFactory; }

        Arguments & getArguments() { return this->_arguments; }
        const Arguments & getArguments() const { return this->_arguments; }
        
    public:
        std::shared_ptr<Game> getGame();
        void setGame(std::shared_ptr<Game> &&game);

        template<typename T, std::enable_if_t<std::is_base_of_v<Game, T>, int> = 0,
                 typename... Args>
        void setGame(Args &&...args) {
            this->setGame(std::make_unique<T>(std::forward<Args>(args)...));
        }

    private:
        void loop();

    public:
        int run(int argc, char *argv[]);
        void stop();

    private:
        Clock _clock;
        std::thread _thread;
        bool _running{false};

        EventBus _eventBus;

        SubsystemManager _subsystemManager;
        ActorFactory _actorFactory;
        WorldFactory _worldFactory;
        ComponentFactory _componentFactory;

        std::shared_ptr<Game> _game{nullptr};

        Arguments _arguments;
    };

    extern Singleton<Engine> engine;
}
