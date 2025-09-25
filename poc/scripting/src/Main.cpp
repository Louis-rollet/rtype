#include <string>
#include <fstream>
#include <sstream>
#include <iostream>

#include <lua.h>
#include <luacode.h>
#include <lualib.h>

#define SCRIPT_PATH "../src/script.luau"

namespace {
    int helloLua(lua_State *L) {
        std::cout << "Hello, Lua!" << std::endl;

        double     number = luaL_checknumber(L, 1);
        const char *name = luaL_checkstring(L, 2);

        std::cout << "Hello, I'm " << name << " and I'm " << number << " years old." << std::endl;

        return 0;
    }    
}

int main(void) {
    std::string scriptBody;
    {
        std::ifstream scriptFile(SCRIPT_PATH);
        std::stringstream scriptStream;

        if (!scriptFile.is_open()) {
            std::cerr << "Failed to open script file: " << SCRIPT_PATH << std::endl;
            return 1;
        }

        scriptStream << scriptFile.rdbuf();
        scriptBody = scriptStream.str();
    }

    lua_State *L = ::luaL_newstate();
    if (!L) {
        std::cerr << "Failed to create Lua state" << std::endl;
        return 1;
    }

    ::luaL_openlibs(L);

    std::size_t scriptBytecodeSize;
    char       *scriptBytecode = ::luau_compile(scriptBody.c_str(), scriptBody.size(), NULL, &scriptBytecodeSize);

    if (!scriptBytecode) {
        std::cerr << "Failed to compile script: " << SCRIPT_PATH << std::endl;
        return 1;
    }

    int result = ::luau_load(L, "=" SCRIPT_PATH, scriptBytecode, scriptBytecodeSize, 0);
    ::free(scriptBytecode);

    if (result != 0) {
        std::cerr << "Failed to load script: " << SCRIPT_PATH << std::endl;

        const char *error = ::lua_tostring(L, -1);
        
        if (error) {
            std::cerr << "Error: " << error << std::endl;
        }

        ::lua_pop(L, 1);

        return 1;
    }

    ::lua_createtable(L, 0, 1);
    ::lua_pushcfunction(L, helloLua, "hello_lua");
    ::lua_setfield(L, -2, "hello_lua");
    ::lua_setglobal(L, "bboc");

    ::luaL_sandbox(L);
    result = ::lua_resume(L, 0, 0);

    if (result != 0) {
        const char *error = ::lua_tostring(L, -1);

        std::cerr << "Failed to execute script: " << SCRIPT_PATH << std::endl
                  << "Error: " << error << std::endl
                  << lua_debugtrace(L);
        return 1;
    }

    ::lua_close(L);

    return 0;
}
