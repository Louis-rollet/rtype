#pragma once

#include "bboc/engine/subsystem/Subsystem.hpp"
#include "bboc/engine/subsystem/SubsystemRunner.hpp"

#include <spdlog/spdlog.h>

#include <typeindex>
#include <unordered_map>
#include <vector>
#include <memory>
#include <condition_variable>
#include <format>
#include <mutex>
#include <string_view>

namespace BBOC {
    class SubsystemManager {
        friend class SubsystemRunner;

        using SubsystemTypeMap     = std::unordered_map<std::type_index, std::shared_ptr<SubsystemRunner>>;
        using SubsystemNameMap     = std::unordered_map<std::string_view, std::shared_ptr<SubsystemRunner>>;
        using WatchedComponentsMap = std::unordered_map<std::type_index, std::shared_ptr<SubsystemRunner>>;

    public:
        template<typename T>
        void add(auto &&...args) {
            const std::type_info  &type = typeid(T);
            const std::type_index &typeIndex = std::type_index(type);

            if (this->_subsystemTypeMap.contains(typeIndex))
                return;

            SPDLOG_DEBUG("Initializing subsystem {}", type.name());

            std::shared_ptr<SubsystemRunner> runner = std::make_shared<SubsystemRunner>(*this, [this, args...] {
                std::shared_ptr<T> subsystem = std::make_shared<T>(args...);

                if (this->_subsystemNameMap.contains(subsystem->getName()))
                    throw std::runtime_error(
                        std::format("Subsystem '{}' clashes its name '{}' with another subsystem",
                                    typeid(T).name(), subsystem->getName())
                    );
                this->_subsystemNameMap.emplace(subsystem->getName(), nullptr);

                return subsystem;
            });

            std::shared_ptr<Subsystem> subsystem = runner->get();

            if (this->_subsystemTypeMap.contains(typeIndex))
                throw std::runtime_error(std::format("Subsystem '{}' already exists", type.name()));

            this->_subsystemTypeMap.emplace(typeIndex, runner);

            SPDLOG_DEBUG("Subsystem {} initialized", type.name());

            this->_subsystemOrder.emplace_back(typeIndex);
        }

        template<typename T>
        void remove() {
            SubsystemTypeMap::iterator it = this->_subsystemTypeMap.find(std::type_index(typeid(T)));

            if (it == this->_subsystemTypeMap.end())
                return;

            std::shared_ptr<SubsystemRunner> runner = it->second;
            runner->stop();

            this->_subsystemTypeMap.erase(it);
            this->_subsystemNameMap.erase(runner->get()->getName());
        }

        template<typename T>
        std::shared_ptr<T> get() {
            return std::dynamic_pointer_cast<T>(
                this->_subsystemTypeMap.at(std::type_index(typeid(T)))->get()
            );
        }

        std::shared_ptr<ISubsystem> get(std::string_view name) const;

        bool has(std::string_view name) const;
        bool has(std::type_index typeIndex) const;

        template<typename T>
        bool has() const {
            return this->has(std::type_index(typeid(T)));
        }

        void start();
        void cycle();
        void stop();
        
        void propagate(const std::weak_ptr<Actor> &actor);
        void propagate(const std::weak_ptr<Actor> &actor, const std::weak_ptr<Component> &component);

    protected:
        void notify();

    private:
        SubsystemTypeMap _subsystemTypeMap;
        SubsystemNameMap _subsystemNameMap;
        std::vector<std::type_index> _subsystemOrder;
        WatchedComponentsMap _watchedComponents;

        std::mutex _syncMutex;
        std::condition_variable _syncCondition;
        int _syncCount = 0;
    };
}
