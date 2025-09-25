#include "bboc/engine/scripting/engine/EventTranslator.hpp"

namespace BBOC {
    void EventTranslator::map(const std::string &typeName, std::type_index typeIndex) {
        std::string className = typeName;
        std::size_t pos = typeName.find_last_of(':');
        if (pos != std::string::npos)
            className = typeName.substr(pos + 1);

        this->_typeMap.emplace(className, typeIndex);
    }

    bool EventTranslator::hasType(const std::string &typeName) const {
        return this->_typeMap.contains(typeName);
    }

    std::type_index EventTranslator::asTypeIndex(const std::string &typeName) const {
        return this->_typeMap.at(typeName);
    }
};
