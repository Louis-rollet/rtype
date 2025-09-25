#pragma once

#include "bboc/engine/res/Resource.hpp"

#include <lua.h>

#include <functional>
#include <unordered_map>
#include <memory>

#include <cstddef>

namespace BBOC {
    class Luau;

    using LuauFunction = std::function<int(Luau &luau)>;

    class Luau {
    private:
        using LuauDestructor = std::function<void(void *)>;

        static constexpr int USERDATA_DTOR_TAG = 0x69;

        static constexpr char NATIVE_CONTEXT[] = "native_context";

        static Resource CLASS_SCRIPT;

    public:
        Luau();
        ~Luau();

        void pushInteger(int v);
        void pushDouble(double v);
        void pushString(std::string_view v);
        void pushBoolean(bool v);
        void pushNil();
        void pushLightUserPtr(void *v);
        void pushFunction(LuauFunction function, std::string_view fnName);

        template<typename T, typename ...Args>
        T & pushUserData(Args &&...args) {
            T *userData = static_cast<T *>(::lua_newuserdatatagged(this->_L, sizeof(T), Luau::USERDATA_DTOR_TAG));
            std::construct_at<T>(userData, std::forward<Args>(args)...);

            this->_userdataDestructors.emplace(userData, [](void *rawUserData) {
                T *userData = static_cast<T *>(rawUserData);
                userData->~T();
            });

            return *userData;
        }

        void pop(int n);
        void pushValue(int stackIndex);
        void remove(int n);
        void replace(int n);
        int getTop();
        int absIndex(int stackIndex);

        bool isNil(int stackIndex);
        bool isNumber(int stackIndex);
        bool isString(int stackIndex);
        bool isBoolean(int stackIndex);
        bool isLightUserPtr(int stackIndex);
        bool isUserPtr(int stackIndex);
        bool isFunction(int stackIndex);
        bool isTable(int stackIndex);

        int toInteger(int stackIndex);
        double toDouble(int stackIndex);
        std::string_view toString(int stackIndex);
        bool toBoolean(int stackIndex);
        void * toLightUserPtr(int stackIndex);

        template<typename T>
        T & toUserPtr(int stackIndex) {
            void *userDataRaw = ::lua_touserdata(this->_L, stackIndex);
            T    *userData    = static_cast<T *>(userDataRaw);

            return *userData;
        }

        LuauFunction toFunction(int stackIndex);

        std::string_view getTypeName(int stackIndex);

        int checkInteger(int stackIndex);
        double checkDouble(int stackIndex);
        std::string_view checkString(int stackIndex);
        bool checkBoolean(int stackIndex);

        void setGlobal(std::string_view name);
        void getGlobal(std::string_view name);
        bool hasGlobal(std::string_view name);

        void setMetatable(int stackIndex);
        int getMetatable(int stackIndex);

        void setField(int index, std::string_view key);
        void getField(int index, std::string_view key);
        bool hasField(int index, std::string_view key);

        void createTable(int nArrayElems, int nDictElems);
        void setTable(int stackIndex);
        void getTable(int stackIndex);
        bool next(int stackIndex);

        void insert(int stackIndex);

        int length(int stackIndex);

        void resume(Luau *context, int nArgs);
        void call(int nArgs, int nResults = LUA_MULTRET);
        int pcall(int nArgs, int nResults = LUA_MULTRET, int errFunc = 9);
        void error(std::string_view message);

        void loadString(std::string_view code, std::string_view name = "=(string)");
        void loadFile(std::string_view path);
        void loadBytecode(const void *buffer, std::size_t size, std::string_view name = "=(bytecode)");

    private:
        lua_State *_L;
        std::unordered_map<void *, LuauDestructor> _userdataDestructors;
    };
}
