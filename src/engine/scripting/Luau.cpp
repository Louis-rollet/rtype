#include "bboc/engine/scripting/Luau.hpp"

#include "bboc/engine/scripting/LuauException.hpp"

#include <lualib.h>
#include <luacode.h>

#include <fstream>
#include <sstream>

#include <cstring>

namespace BBOC {
    BBOC_RESOURCE(Luau, CLASS_SCRIPT, "engine/scripting/class.luau");

    Luau::Luau() {
        this->_L = ::luaL_newstate();
        ::luaL_openlibs(this->_L);

        this->pushLightUserPtr(const_cast<char *>(Luau::NATIVE_CONTEXT));
        this->pushLightUserPtr(this);
        this->setTable(LUA_REGISTRYINDEX);

        {
            lua_Destructor userDataDtor = [](lua_State *state, void *rawUserData) {
                ::lua_pushlightuserdata(state, const_cast<char *>(Luau::NATIVE_CONTEXT));
                ::lua_gettable(state, LUA_REGISTRYINDEX);

                Luau *self = static_cast<Luau *>(::lua_tolightuserdata(state, -1));
                self->_userdataDestructors.at(rawUserData)(rawUserData);
            };
            ::lua_setuserdatadtor(this->_L, USERDATA_DTOR_TAG, userDataDtor);
        }

        {
            static std::string classScriptRep(
                static_cast<const char *>(Luau::CLASS_SCRIPT.data()),
                Luau::CLASS_SCRIPT.size()
            );
            this->loadString(classScriptRep, "(internal)");
            this->resume(nullptr, 0);
        }
    }

    Luau::~Luau() {
        ::lua_gc(this->_L, LUA_GCCOLLECT, 0);
        ::lua_close(this->_L);
    }

    void Luau::pushInteger(int v) {
        ::lua_pushinteger(this->_L, v);
    }

    void Luau::pushDouble(double v) {
        ::lua_pushnumber(this->_L, v);
    }

    void Luau::pushString(std::string_view v) {
        ::lua_pushstring(this->_L, v.data());
    }

    void Luau::pushBoolean(bool v) {
        ::lua_pushboolean(this->_L, v);
    }

    void Luau::pushNil() {
        ::lua_pushnil(this->_L);
    }

    void Luau::pushLightUserPtr(void *v) {
        ::lua_pushlightuserdata(this->_L, v);
    }

    void Luau::pushFunction(LuauFunction function, std::string_view fnName) {
        ::lua_CFunction wrappedFunction{[](lua_State *state) -> int {
            void *rawWrappedFunction = ::lua_touserdata(state, lua_upvalueindex(1));
            LuauFunction *wrappedFunction = static_cast<LuauFunction *>(rawWrappedFunction);

            ::lua_pushlightuserdata(state, const_cast<char *>(Luau::NATIVE_CONTEXT));
            ::lua_gettable(state, LUA_REGISTRYINDEX);

            Luau *self = static_cast<Luau *>(::lua_tolightuserdata(state, -1));
            ::lua_pop(state, 1);
            return (*wrappedFunction)(*self);
        }};

        void *funcUserData = ::lua_newuserdata(this->_L, sizeof(LuauFunction));
        std::memset(funcUserData, 0, sizeof(LuauFunction));
        *reinterpret_cast<LuauFunction *>(funcUserData) = std::move(function);
        ::lua_pushcclosurek(this->_L, wrappedFunction, fnName.data(), 1, nullptr);
    }

    void Luau::pop(int n) {
        ::lua_pop(this->_L, n);
    }

    void Luau::remove(int n) {
        ::lua_remove(this->_L, n);
    }

    void Luau::replace(int n) {
        ::lua_replace(this->_L, n);
    }

    void Luau::pushValue(int stackIndex) {
        ::lua_pushvalue(this->_L, stackIndex);
    }

    int Luau::getTop() {
        return ::lua_gettop(this->_L);
    }

    int Luau::absIndex(int stackIndex) {
        return ::lua_absindex(this->_L, stackIndex);
    }

    bool Luau::isNil(int stackIndex) {
        return !!lua_isnil(this->_L, stackIndex);
    }

    bool Luau::isNumber(int stackIndex) {
        return !!::lua_isnumber(this->_L, stackIndex);
    }

    bool Luau::isString(int stackIndex) {
        return !!::lua_isstring(this->_L, stackIndex);
    }

    bool Luau::isBoolean(int stackIndex) {
        return !!lua_isboolean(this->_L, stackIndex);
    }

    bool Luau::isLightUserPtr(int stackIndex) {
        return !!lua_islightuserdata(this->_L, stackIndex);
    }

    bool Luau::isUserPtr(int stackIndex) {
        return !!::lua_isuserdata(this->_L, stackIndex);
    }

    bool Luau::isFunction(int stackIndex) {
        return !!lua_isfunction(this->_L, stackIndex);
    }

    bool Luau::isTable(int stackIndex) {
        return !!lua_istable(this->_L, stackIndex);
    }

    int Luau::toInteger(int stackIndex) {
        return ::lua_tointegerx(this->_L, stackIndex, nullptr);
    }

    double Luau::toDouble(int stackIndex) {
        return ::lua_tonumberx(this->_L, stackIndex, nullptr);
    }
    
    std::string_view Luau::toString(int stackIndex) {
        return ::lua_tostring(this->_L, stackIndex);
    }

    bool Luau::toBoolean(int stackIndex) {
        return ::lua_toboolean(this->_L, stackIndex);
    }

    void * Luau::toLightUserPtr(int stackIndex) {
        return ::lua_tolightuserdata(this->_L, stackIndex);
    }

    LuauFunction Luau::toFunction(int stackIndex) {
        lua_CFunction rawFunction = ::lua_tocfunction(this->_L, stackIndex);
        return [rawFunction](Luau &luau) -> int {
            return rawFunction(luau._L);
        };
    }

    std::string_view Luau::getTypeName(int stackIndex) {
        return ::lua_typename(this->_L, ::lua_type(this->_L, stackIndex));
    }

    int Luau::checkInteger(int stackIndex) {
        return ::luaL_checkinteger(this->_L, stackIndex);
    }

    double Luau::checkDouble(int stackIndex) {
        return ::luaL_checknumber(this->_L, stackIndex);
    }

    std::string_view Luau::checkString(int stackIndex) {
        std::size_t size = 0;
        return ::luaL_checklstring(this->_L, stackIndex, &size);
    }

    bool Luau::checkBoolean(int stackIndex) {
        return ::luaL_checkboolean(this->_L, stackIndex);
    }

    void Luau::setGlobal(std::string_view name) {
        ::lua_setglobal(this->_L, name.data());
    }

    void Luau::getGlobal(std::string_view name) {
        ::lua_getglobal(this->_L, name.data());
    }

    bool Luau::hasGlobal(std::string_view name) {
        this->getGlobal(name);
        bool isDefined = !this->isNil(-1);

        this->pop(1);
        return isDefined;
    }

    void Luau::setMetatable(int stackIndex) {
        ::lua_setmetatable(this->_L, stackIndex);
    }

    int Luau::getMetatable(int stackIndex) {
        return ::lua_getmetatable(this->_L, stackIndex);
    }

    void Luau::setField(int index, std::string_view key) {
        ::lua_setfield(this->_L, index, key.data());
    }

    void Luau::getField(int index, std::string_view key) {
        ::lua_getfield(this->_L, index, key.data());
    }

    bool Luau::hasField(int index, std::string_view key) {
        ::lua_getfield(this->_L, index, key.data());

        bool result = ::lua_type(this->_L, -1) != LUA_TNIL;
        ::lua_pop(this->_L, 1);
        return result;
    }

    void Luau::createTable(int nArrayElems, int nDictElems) {
        ::lua_createtable(this->_L, nArrayElems, nDictElems);
    }

    void Luau::setTable(int stackIndex) {
        ::lua_settable(this->_L, stackIndex);
    }

    void Luau::getTable(int stackIndex) {
        ::lua_gettable(this->_L, stackIndex);
    }

    bool Luau::next(int stackIndex) {
        return !!::lua_next(this->_L, stackIndex);
    }

    void Luau::insert(int stackIndex) {
        ::lua_insert(this->_L, stackIndex);
    }

    int Luau::length(int stackIndex) {
        return ::lua_objlen(this->_L, stackIndex);
    }

    void Luau::resume(Luau *context, int nArgs) {
        if (::lua_resume(this->_L, context ? context->_L : nullptr, nArgs) == 0)
            return;

        std::stringstream errorStream;
        errorStream << ::lua_tostring(this->_L, -1) << std::endl
                    << ::lua_debugtrace(this->_L);

        throw LuauRuntimeError(errorStream.str());
    }

    void Luau::call(int nArgs, int nResults) {
        ::lua_call(this->_L, nArgs, nResults);
    }

    int Luau::pcall(int nArgs, int nResults, int errFunc) {
        return ::lua_pcall(this->_L, nArgs, nResults, errFunc);
    }

    void Luau::error(std::string_view message) {
        ::luaL_errorL(this->_L, "%s", message.data());
    }

    void Luau::loadString(std::string_view code, std::string_view name) {
        std::size_t scriptBytecodeSize;
        char       *scriptBytecode = ::luau_compile(code.data(), code.size(), nullptr, &scriptBytecodeSize);

        if (!scriptBytecode) {
            std::string_view error = ::lua_tostring(this->_L, -1);
            throw LuauScriptException("Failed to compile script: " + std::string(error));
        }

        int result = ::luau_load(this->_L, name.data(), scriptBytecode, scriptBytecodeSize, 0);
        ::free(scriptBytecode);

        if (result != 0) {
            std::string_view error = ::lua_tostring(this->_L, -1);
            throw LuauScriptException("Failed to load script: " + std::string(error));
        }
    }

    void Luau::loadFile(std::string_view path) {
        std::string scriptBody;
        std::string scriptFilePath(path);

        {
            std::ifstream scriptFile(scriptFilePath);
            std::stringstream scriptStream;
            if (!scriptFile.is_open())
                throw LuauScriptException("Failed to open script file '" + scriptFilePath + '"');
            scriptStream << scriptFile.rdbuf();
            scriptBody = scriptStream.str();
        }

        this->loadString(scriptBody, "=" + scriptFilePath);
    }

    void Luau::loadBytecode(const void *buffer, std::size_t size, std::string_view name) {
        int result = ::luau_load(this->_L, name.data(), static_cast<char *>(const_cast<void *>(buffer)), size, 0);

        if (result != 0) {
            std::string_view error = ::lua_tostring(this->_L, -1);
            throw LuauScriptException("Failed to load buffer: " + std::string(error));
        }
    }
}
