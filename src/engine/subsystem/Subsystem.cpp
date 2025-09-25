#include "bboc/engine/subsystem/Subsystem.hpp"

#include <spdlog/spdlog.h>

namespace BBOC {
    Subsystem::Subsystem(std::string name) : _name(std::move(name)) {
        // For the curious one, there is no need to unsubscribe from the event bus as the event bus' lifetime is
        // tied to the subsystem itself.
        // Unsubscribing is only required if you happen to use a common bus between objects.

        this->_eventBus.subscribe<ComponentProcessedEvent>(this, &Subsystem::handleWatchedComponents);
        this->_eventBus.subscribe<ActorProcessedEvent>(this, &Subsystem::handleWatchedActors);
    }

    void Subsystem::handleWatchedComponents(const ComponentProcessedEvent &event) {
        std::type_index type(event.type);

        if (!this->_watchedComponents.contains(type) ||
            event.actor.expired() || event.component.expired())
            return;

        this->_watchedComponents.at(type)(event.actor.lock(), event.component.lock());
    }

    void Subsystem::handleWatchedActors(const ActorProcessedEvent &event) {
        if (event.actor.expired())
            return;

        for (const auto &handler : this->_watchedActors)
            handler(event.actor.lock());
    }

    void Subsystem::watchActors(ActorHandlerFunction handler) {
        this->_watchedActors.push_back(handler);
    }

    void Subsystem::watchComponents(const std::type_info &type, ComponentHandlerFunction handler)
    {
        if (this->_watchedComponents.contains(type))
            return;

        this->_watchedComponents.emplace(type, handler);
    }

    void Subsystem::cycle() {
        this->_canLoop = true;
        this->_syncCondition.notify_one();
    }

    void Subsystem::trip() {
        this->_tripped = true;
    }

    void Subsystem::tick() {
        if (this->_tripped) {
            this->_clock.stop();
            this->_tripped = false;
            return;
        }

        // Lock the subsystem thread until the engine has decided to unlock it
        {
            std::unique_lock<std::mutex> lock(this->_syncMutex);

            this->_syncCondition.wait(lock, [this] { return this->_canLoop; });
            this->_canLoop = false;
        }

        this->_clock.start();
        this->preUpdate();

        this->_eventBus.process();
        this->postUpdate(this->_delta);

        this->_clock.stop();

        double targetCycleTime = this->_clock.getTargetCycleTime();

        if (this->_clock.getDelta() > targetCycleTime &&
            ++this->_lagCounter > Subsystem::LAG_THRESHOLD) {
            SPDLOG_WARN("Subsystem '{}' is above budget of {:.{}f}ms by {:.{}f}ms",
                        typeid(*this).name(),
                        targetCycleTime, 2,
                        this->_clock.getDelta() - targetCycleTime, 2);
            this->_lagCounter = 0;
        }

        this->_delta = this->_clock.getTargetCycleTime() + std::max(0.0, this->_clock.getDelta() - this->_clock.getTargetCycleTime());
        this->_clock.reset();
    }
}
