#pragma once

#include "bboc/engine/scripting/bridge/LuauBridge.hpp"

#include "bboc/engine/scripting/LuauArgChecker.hpp"
#include "bboc/engine/scripting/LuauInstanceSet.hpp"

#include "bboc/engine/scripting/stem/ILuauStem.hpp"

#include <rfl.hpp>

namespace BBOC {
    template<typename TClass>
    class LuauStem : public LuauBridge<TClass>, virtual public ILuauStem {
        template<typename T>
        friend struct Detail::LuauTypeCheckerModel;

    public:
        LuauStem(Luau &context, std::string_view name) :
            LuauBridge<TClass>(context, name),
            _ctorName(std::format("{}()", name)) {
            this->map(LuauStem::CONSTRUCTOR_FIELD, &LuauStem::constructObject);
        }

        virtual ~LuauStem() {
            LuauInstanceSet instanceSet(this->l());
            instanceSet.resetObject(this);
        }

        void pushSelf() override {
            LuauInstanceSet instanceSet(this->l());
            instanceSet.getObject(this);
        }

    private:
        void __setup__() override {
            this->l().getGlobal(ILuauStem::BASE_CLASS_NAME);
            if (this->l().isNil(-1)) {
                throw LuauBridgeException(
                    std::format("Cannot create instance of Luau class '{}' because the base class isn't "
                                "in the global table", this->getTypeName())
                );
            }
            this->l().getField(-1, "extend");
            this->l().pushValue(-2);
            this->l().call(1, 1);

            this->l().remove(-2);
        }

        LuauFunction wrapMethod(LuauBridge<TClass>::LuauMethod &&method) override {
            LuauFunction wrapperFunc = [this, method](Luau &luau) -> int {
                LuauStem<TClass> *userDataBase;
                
                if (Detail::LuauTypeCheckerModel<LuauStem<TClass> &>::checkType(luau, 1))
                    userDataBase = &Detail::LuauTypeCheckerModel<LuauStem<TClass> &>::getValue(luau, 1);
                else {
                    // Stativ method invocation
                    userDataBase = this;
                }

                #if defined(__GNUC__) || defined(__clang__)
                TClass &userData = static_cast<TClass &>(*userDataBase);
                #elif defined(_MSC_VER)
                // MSVC C2240 bug workaround
                TClass &userData = dynamic_cast<TClass &>(*userDataBase);
                #else
                    #error Compiler not supported
                #endif

                return (userData.*method)();
            };

            return wrapperFunc;
        }
        
        int constructObject() {
            this->l().pushValue(1);

            TClass &clone = this->l().template pushUserData<TClass>(this->l());
            #if defined(__GNUC__) || defined(__clang__)
            LuauStem<TClass> &cloneBase = static_cast<LuauStem<TClass> &>(clone);
            #elif defined(_MSC_VER)
            // MSVC C2240 bug workaround
            LuauStem<TClass> &cloneBase = dynamic_cast<LuauStem<TClass> &>(clone);
            #else
                #error Compiler not supported
            #endif

            this->l().setField(-2, ILuauStem::USERDATA_FIELD);

            this->l().replace(1);

            {
                this->l().pushValue(1);
                LuauInstanceSet instanceSet(this->l());
                instanceSet.setObject(clone);
            }

            cloneBase.__init__();
            this->l().pushValue(1);

            return 1;
        }

    private:
        std::string _ctorName;
    };

    #define BBOC_LUAU_STEM_ARGCHECK(T, ...) \
        BBOC_LUAU_ARGCHECK(T, LuauStem<T> &, ## __VA_ARGS__)
    #define BBOC_LUAU_STEM_PARTIAL_ARGCHECK(T, ...) \
        BBOC_LUAU_PARTIAL_ARGCHECK(T, LuauStem<T> &, ## __VA_ARGS__)

    #define BBOC_LUAU_CTOR_ARGCHECK(T, ...) \
        BBOC_LUAU_ARGCHECK(T, AnyType, __VA_ARGS__)
    #define BBOC_LUAU_CTOR_PARTIAL_ARGCHECK(T, ...) \
        BBOC_LUAU_PARTIAL_ARGCHECK(T, AnyType, __VA_ARGS__)

    namespace Detail {
        template<typename T>
        struct LuauTypeCheckerModel<LuauStem<T> &> {
            static constexpr std::string name() { return rfl::type_name_t<T>().name(); }

            static constexpr bool checkType(Luau &luau, int argIndex) {
                if (!(luau.isTable(argIndex) &&
                      luau.hasField(argIndex, ILuauStem::USERDATA_FIELD)))
                    return false;

                luau.getField(argIndex, ILuauStem::USERDATA_FIELD);
                bool isUserPtr = luau.isUserPtr(-1);
                bool isTargetUserData = false;

                if (isUserPtr) {
                    void *userDataRaw = luau.toUserPtr<void *>(-1);
                    isTargetUserData = reinterpret_cast<T *>(userDataRaw) != nullptr;
                }
                luau.pop(1);

                return isUserPtr && isTargetUserData;
            }

            static constexpr LuauStem<T> & getValue(Luau &luau, int argIndex) {
                luau.getField(argIndex, LuauStem<T>::USERDATA_FIELD);
                if (!luau.isUserPtr(-1)) {
                    luau.pop(1);
                    luau.error(
                        std::format("Attempt to access native stem object with an invalid '{}' field",
                                    ILuauStem::USERDATA_FIELD)
                    );
                }

                LuauStem<T> &userData = luau.toUserPtr<LuauStem<T>>(-1);
                luau.pop(1);

                return userData;
            }
        };
    };

    template<typename TClass>
    inline TClass * makeInstance(Luau &luau, std::string_view typeName, int nArgs = -1) {
        if (nArgs < 0)
            nArgs = luau.getTop();

        luau.getGlobal(typeName);
        if (!luau.isTable(-1)) {
            luau.error(std::format("Attempt to make instance of unknown class '{}'", typeName));
            return nullptr;
        }

        luau.getMetatable(-1);
        luau.getField(-1, "__call");

        luau.pushValue(-3);
        for (int i = 1; i <= nArgs; i++)
            luau.pushValue(i);
        luau.call(1 + nArgs, 1);

        luau.getField(-1, ILuauStem::USERDATA_FIELD);
        if (luau.isNil(-1)) {
            luau.pop(4);
            return nullptr;
        }

        ILuauStem *userDataRaw = &luau.toUserPtr<ILuauStem>(-1);

        if (TClass *userData = dynamic_cast<TClass *>(userDataRaw)) {
            // Pop everything but the newly created object
            luau.pop(1);
            for (int i = 0; i < 2; i++)
                luau.remove(-2);
            return userData;
        }

        luau.pop(4);
        return nullptr;
    }

    template<typename TClass>
    inline TClass * asInstance(Luau &luau, int stackIndex) {
        if (!(luau.isTable(stackIndex) &&
              luau.hasField(stackIndex, ILuauStem::USERDATA_FIELD)))
            return nullptr;

        luau.getField(stackIndex, ILuauStem::USERDATA_FIELD);
        ILuauStem &userDataRaw = luau.toUserPtr<ILuauStem>(-1);
        TClass *userData = dynamic_cast<TClass *>(&userDataRaw);
        luau.pop(1);

        return userData;
    }
};
