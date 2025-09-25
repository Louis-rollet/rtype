#pragma once

#include "bboc/engine/scripting/Luau.hpp"
#include "bboc/engine/scripting/bridge/ILuauBridge.hpp"

#include <memory>

namespace BBOC {
    class LuauObjectManager {
    public:
        LuauObjectManager(Luau &luau);
        virtual ~LuauObjectManager() = default;

        template<typename T>
        void expose() {
            this->_objects.emplace_back(std::make_unique<T>(this->_luau));
        }

    private:
        Luau &_luau;
        std::vector<std::unique_ptr<ILuauBridge>> _objects;
    };
};
