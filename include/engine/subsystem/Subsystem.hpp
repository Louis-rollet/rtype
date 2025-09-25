#pragma once

#include "bboc/engine/subsystem/ISubsystem.hpp"

#include "bboc/engine/subsystem/event/ComponentProcessedEvent.hpp"
#include "bboc/engine/subsystem/event/ActorProcessedEvent.hpp"

#include "bboc/engine/util/Clock.hpp"

#include "bboc/engine/event/EventBus.hpp"

#include "bboc/engine/actor/Actor.hpp"
#include "bboc/engine/component/Component.hpp"

#include <functional>
#include <condition_variable>

namespace BBOC {
    class Subsystem : public ISubsystem {
        friend class SubsystemRunner;
        friend class SubsystemManager;

        using ComponentHandlerFunction = std::function<void(const std::shared_ptr<Actor> &,
                                                            const std::shared_ptr<Component> &)>;
        template<typename T>
        using ComponentHandlerMethod   = void (T::*)(const std::shared_ptr<Actor> &, const std::shared_ptr<Component> &);
        using ComponentHandlerMap      = std::unordered_map<std::type_index, ComponentHandlerFunction>;

        using ActorHandlerFunction = std::function<void(const std::shared_ptr<Actor> &)>;
        template<typename T>
        using ActorHandlerMethod   = void (T::*)(const std::shared_ptr<Actor> &);
        using ActorHandlerList     = std::vector<ActorHandlerFunction>;

        // Lag threshold before a logging message is sent
        static constexpr int LAG_THRESHOLD = 100;

    public:
        Subsystem(std::string name);

    private:
        void handleWatchedComponents(const ComponentProcessedEvent &event);
        void handleWatchedActors(const ActorProcessedEvent &event);

    protected:
        void watchComponents(const std::type_info &type, ComponentHandlerFunction handler);
        template<typename T, typename = ComponentLike<T>,
                 typename U>
        void watchComponents(ComponentHandlerMethod<U> method) {
            this->watchComponents(typeid(T),
                [this, method](const std::shared_ptr<Actor> &actor, const std::shared_ptr<Component> &component) {
                    U *self = static_cast<U *>(this);
                    (self->*method)(actor, component);
                });
        }

        const ComponentHandlerMap & getWatchedComponents() const { return this->_watchedComponents; }

        void watchActors(ActorHandlerFunction handler);
        template<typename T>
        void watchActors(ActorHandlerMethod<T> method) {
            this->watchActors(
                [this, method](const std::shared_ptr<Actor> &actor) {
                    T *self = static_cast<T *>(this);
                    (self->*method)(actor);
                });
        }

    public:
        [[nodiscard]] const std::string & getName() const override { return this->_name; }

        [[nodiscard]] EventBus & getEventBus() override { return this->_eventBus; }
        [[nodiscard]] const EventBus & getEventBus() const override { return this->_eventBus; }

    private:
        void cycle() override;
        void trip() override;
        void tick() override;

    public:
        virtual void preUpdate() {}
        virtual void postUpdate([[maybe_unused]] double delta) {}

    private:
        std::string _name;

        Clock _clock;
        double _delta{0.0};
        int _lagCounter{0};

        std::mutex _syncMutex;
        std::condition_variable _syncCondition;
        bool _canLoop{false};

        bool _tripped{false};

        EventBus _eventBus;

        ComponentHandlerMap _watchedComponents;
        ActorHandlerList _watchedActors;
    };
}
