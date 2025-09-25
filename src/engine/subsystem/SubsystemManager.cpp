#include "bboc/engine/subsystem/SubsystemManager.hpp"

#include "bboc/engine/subsystem/event/ComponentProcessedEvent.hpp"

#include <spdlog/spdlog.h>

namespace BBOC {
    void SubsystemManager::start() {
        for (const std::type_index &subsystemType : this->_subsystemOrder) {
            auto &runner = this->_subsystemTypeMap.at(subsystemType);
            runner->start();
            this->_subsystemNameMap.at(runner->get()->getName()) = runner;
        }

        for (auto & [_, runner] : this->_subsystemTypeMap) {
            for (const auto &[type, handler] : runner->get()->getWatchedComponents()) {
                std::shared_ptr<Subsystem> subsystem = runner->get();

                if (this->_watchedComponents.contains(type)) {
                    SPDLOG_WARN("Subsystem '{}' is trying to watch component '{}' which is already being watched",
                                typeid(subsystem.get()).name(), type.name());
                    continue;
                }

                SPDLOG_TRACE("Subsystem '{}' is watching component '{}'",
                             typeid(subsystem.get()).name(), type.name());
                this->_watchedComponents.emplace(type, runner);
            }
        }

        SPDLOG_DEBUG("All subsystems have been started");
    }

    void SubsystemManager::cycle() {
        {
            std::unique_lock<std::mutex> lock(this->_syncMutex);
            this->_syncCount = this->_subsystemTypeMap.size();
        }

        for (auto & [_, subsystem] : this->_subsystemTypeMap) {
            subsystem->cycle();
        }

        {
            std::unique_lock<std::mutex> lock(this->_syncMutex);
            this->_syncCondition.wait(lock, [this] { return this->_syncCount == 0; });
        }
    }

    void SubsystemManager::stop() {
        for (auto it = this->_subsystemOrder.rbegin(); it != this->_subsystemOrder.rend(); ++it) {
            std::shared_ptr<SubsystemRunner> runner = this->_subsystemTypeMap.at(*it);
            runner->stop();
        }

        SPDLOG_DEBUG("All subsystems have been stopped");
    }

    void SubsystemManager::propagate(const std::weak_ptr<Actor> &actor) {
        if (actor.expired())
            return;

        for (auto & [_, runner] : this->_subsystemTypeMap) {
            std::shared_ptr<Subsystem> subsystem = runner->get();
            subsystem->getEventBus().emit<ActorProcessedEvent>(actor);
        }
    }

    void SubsystemManager::propagate(const std::weak_ptr<Actor> &actor, const std::weak_ptr<Component> &component) {
        if (actor.expired() || component.expired())
            return;

        const std::type_info &type = typeid(*component.lock());
        auto it = this->_watchedComponents.find(type);

        if (it == this->_watchedComponents.end())
            return;

        it->second->get()->getEventBus().emit<ComponentProcessedEvent>(type, actor, component);
    }

    void SubsystemManager::notify() {
        std::unique_lock<std::mutex> lock(this->_syncMutex);

        this->_syncCount--;

        if (this->_syncCount == 0)
            this->_syncCondition.notify_one();
    }

    std::shared_ptr<ISubsystem> SubsystemManager::get(std::string_view name) const {
        return this->_subsystemNameMap.at(name)->get();
    }

    bool SubsystemManager::has(std::string_view name) const {
        return this->_subsystemNameMap.contains(name);
    }

    bool SubsystemManager::has(std::type_index typeIndex) const {
        return this->_subsystemTypeMap.contains(typeIndex);
    }
}
