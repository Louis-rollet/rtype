#pragma once

#include "bboc/engine/scripting/LuauException.hpp"

#include <string>

namespace BBOC {
    struct LuauBridgeException : LuauScriptException {
        LuauBridgeException(const std::string &message) :
            LuauScriptException(message) {}
    };
};
