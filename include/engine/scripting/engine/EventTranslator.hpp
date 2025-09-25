#pragma once

#include "bboc/engine/event/Event.hpp"
#include "bboc/engine/event/IEvent.hpp"

#include "bboc/engine/scripting/Luau.hpp"

#include <rfl.hpp>

#include <typeindex>
#include <string>
#include <unordered_map>

namespace BBOC {
    class EventTranslator {
    public:
        void map(const std::string &typeName, std::type_index typeIndex);

        template<typename T>
        void map() {
            this->map(rfl::type_name_t<T>().name(), std::type_index(typeid(T)));
        }

        bool hasType(const std::string &typeName) const;
        std::type_index asTypeIndex(const std::string &typeName) const;

    private:
        std::unordered_map<std::string, std::type_index> _typeMap;
    };
};
