#pragma once

#include <string>
#include <stdexcept>

namespace BBOC {
    struct LuauException : std::runtime_error {
        LuauException(const std::string &message) :
            std::runtime_error(message) {}
    };

    struct LuauScriptException : LuauException {
        LuauScriptException(const std::string &message) :
            LuauException(message) {}
    };

    struct LuauRuntimeError : LuauScriptException {
        LuauRuntimeError(const std::string &message) :
            LuauScriptException(message) {}
    };

    struct LuauConversionException : LuauScriptException {
        LuauConversionException(const std::string &message) :
            LuauScriptException(message) {}
    };

    struct LuauArgumentException : LuauScriptException {
        LuauArgumentException(const std::string &message) :
            LuauScriptException(message) {}
    };
}
