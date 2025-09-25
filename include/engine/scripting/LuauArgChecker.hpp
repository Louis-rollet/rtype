#pragma once

#include "bboc/engine/scripting/Luau.hpp"

#include <rfl.hpp>

#include <format>
#include <string>

namespace BBOC {
    struct AnyType {};

    namespace Detail {
        template<typename T>
        struct LuauTypeCheckerModel {
            static constexpr std::string name() {
                static_assert(false, "Unsupported type");
                return "(unknown)"; // dummy value
            }

            static constexpr bool checkType(Luau &, int) {
                static_assert(false, "Unsupported type");
                return false; // dummy value
            }

            static constexpr T getValue(Luau &, int) {
                static_assert(false, "Unsupported type");
                return T(); // dummy value
            }
        };

        template<>
        struct LuauTypeCheckerModel<AnyType> {
            static constexpr std::string name() { return "any"; }
            static bool checkType(Luau &, int) { return true; }
            static AnyType getValue(Luau &, int) { return {}; }
        };

        template<>
        struct LuauTypeCheckerModel<bool> {
            static constexpr std::string name() { return "boolean"; }
            static bool checkType(Luau &luau, int argIndex) { return luau.isBoolean(argIndex); }
            static bool getValue(Luau &luau, int argIndex) { return luau.toBoolean(argIndex); }
        };

        template<>
        struct LuauTypeCheckerModel<int> {
            static constexpr std::string name() { return "number"; }
            static bool checkType(Luau &luau, int argIndex) { return luau.isNumber(argIndex); }
            static int getValue(Luau &luau, int argIndex) { return luau.toInteger(argIndex); }
        };

        template<>
        struct LuauTypeCheckerModel<float> {
            static constexpr std::string name() { return "number"; }
            static bool checkType(Luau &luau, int argIndex) { return luau.isNumber(argIndex);}
            static float getValue(Luau &luau, int argIndex) { return static_cast<float>(luau.toDouble(argIndex)); }
        };

        template<>
        struct LuauTypeCheckerModel<double> {
            static constexpr std::string name() { return "number"; }
            static bool checkType(Luau &luau, int argIndex) { return luau.isNumber(argIndex); }
            static double getValue(Luau &luau, int argIndex) { return luau.toDouble(argIndex); }
        };

        template<>
        struct LuauTypeCheckerModel<std::string_view> {
            static constexpr std::string name() { return "string"; }
            static bool checkType(Luau &luau, int argIndex) { return luau.isString(argIndex); }
            static std::string_view getValue(Luau &luau, int argIndex) { return luau.toString(argIndex); }
        };

        template<>
        struct LuauTypeCheckerModel<BBOC::LuauFunction> {
            static constexpr std::string name() { return "callable"; }
            static bool checkType(Luau &luau, int argIndex) { return luau.isFunction(argIndex); }
            static BBOC::LuauFunction getValue(Luau &luau, int argIndex) { return luau.toFunction(argIndex); }
        };
    };

    namespace {
        template<typename T, typename TArg, typename ...TOtherArgs>
        struct LuauTypeChecker {
            static constexpr void checkTypes(Luau &luau, const std::string &funcName, int argIndex = 1) {
                if (!Detail::LuauTypeCheckerModel<TArg>::checkType(luau, argIndex)) {
                    luau.error(
                        std::format("Method {}::{} expected arg #{} to be a `{}` (C++ type `{}`), got `{}`",
                                    rfl::type_name_t<T>().name(), funcName,
                                    argIndex, Detail::LuauTypeCheckerModel<TArg>::name(), rfl::type_name_t<TArg>().name(),
                                    luau.getTypeName(argIndex))
                    );
                    return;
                }
                if constexpr (sizeof...(TOtherArgs) > 0)
                    return LuauTypeChecker<T, TOtherArgs...>::checkTypes(luau, funcName, argIndex + 1);
            }

            static constexpr std::tuple<TArg, TOtherArgs...> getValues(Luau &luau, int argIndex = 1) {
                std::tuple<TArg> argValue{Detail::LuauTypeCheckerModel<TArg>::getValue(luau, argIndex)};

                if constexpr (sizeof...(TOtherArgs) == 0)
                    return argValue;
                else
                    return std::tuple_cat(
                        argValue,
                        LuauTypeChecker<T, TOtherArgs...>::getValues(luau, argIndex + 1)
                    );
            }
        };
    };

    template<typename T, typename ...TArgs>
    class LuauArgChecker {
    public:
        LuauArgChecker(Luau &context, std::string &&funcName = "(anonymous)", bool partial = false) :
            _context(context),
            _funcName(std::move(funcName)) {
            bool notEnoughArgs = (partial  && this->_context.getTop() * 1ul < sizeof...(TArgs)) ||
                                 (!partial && this->_context.getTop() * 1ul != sizeof...(TArgs));

            if (notEnoughArgs) {
                this->_context.error(
                    std::format("Method {}::{} expected {} argument(s), but {} argument(s) were provided",
                                rfl::type_name_t<T>().name(), this->_funcName,
                                sizeof...(TArgs), this->_context.getTop())
                );
                return;
            }

            if constexpr (sizeof...(TArgs) > 0)
                LuauTypeChecker<T, TArgs...>::checkTypes(this->_context, this->_funcName);
        }

        std::tuple<TArgs...> values() {
            if constexpr (sizeof...(TArgs) == 0)
                return {};
            else
                return LuauTypeChecker<T, TArgs...>::getValues(this->_context);
        }

    private:
        Luau &_context;
        std::string _funcName;
    };

    #define BBOC_LUAU_ARGCHECK(T, ...) \
        BBOC::LuauArgChecker<T, ##__VA_ARGS__>(this->l(), __func__).values()
    #define BBOC_LUAU_PARTIAL_ARGCHECK(T, ...) \
        BBOC::LuauArgChecker<T, ##__VA_ARGS__>(this->l(), __func__, true).values()
};
