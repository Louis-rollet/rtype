#pragma once

#include "bboc/engine/scripting/Luau.hpp"
#include "bboc/engine/scripting/bridge/ILuauBridge.hpp"
#include "bboc/engine/scripting/bridge/LuauBridgeException.hpp"

#include <rfl.hpp>

#include <format>
#include <unordered_map>

namespace BBOC {
    template<typename TClass>
    class LuauBridge : virtual public ILuauBridge {
        template<typename T, typename ...Args>
        friend class LuauArgChecker;

    public:
        using LuauMethod = int (TClass::*)();
    private:
        using LuauMethodMap = std::unordered_map<std::string, LuauMethod>;

    public:
        LuauBridge(Luau &context, const std::string_view &name) :
            _context(context),
            _objectName(name) {}

        [[nodiscard]] const std::string & getTypeName() const override { return this->_objectName; }

    protected:
        Luau & l() { return this->_context; }

        void map(const std::string &name, LuauMethod method) {
            rfl::type_name_t<TClass> typeName;

            if (this->_sealed)
                throw LuauBridgeException(
                    std::format("Cannot map method '{}::{}' to a native C++ class that is already sealed",
                                typeName.name(), name)
                );
            else if (this->_methods.contains(name))
                throw LuauBridgeException(
                    std::format("Method '{}::{}' is already mapped to a native C++ class",
                                typeName.name(), name)
                );

            this->_methods.emplace(name, method);
        }

        // FIXME: Add an std::enable_if<std::derived_from<T, TClass>>
        template<typename T>
        void map(const std::string &name, int (T::*method)()) {
            this->map(name, reinterpret_cast<LuauMethod>(method));
        }

        void seal() {
            if (this->_sealed)
                throw LuauBridgeException(
                    std::format("Cannot seal native C++ class '{}' because it is already sealed",
                                rfl::type_name_t<TClass>().name())
                );

            // Check if we need to declare the class "type" in the global table
            this->l().getGlobal(this->getTypeName());
            bool isNil = this->l().isNil(-1);
            this->l().pop(1);

            if (!isNil)
                return;

            // Yup, so we construct a table with the mapped methods
            this->__setup__();

            for (auto &[name, method] : this->_methods) {
                LuauFunction wrapperFunc = this->wrapMethod(std::move(method));

                this->l().pushFunction(std::move(wrapperFunc), name);
                this->l().setField(-2, name);
            }

            this->_sealed = true;

            this->l().setGlobal(this->getTypeName());
        }

    protected:
        virtual void __setup__() {
            this->l().createTable(0, 0);
        }

    private:
        virtual LuauFunction wrapMethod(LuauMethod &&method) {
            LuauFunction wrapperFunc =
                [this, &method](Luau &) -> int {
                    #if defined(__GNUC__) || defined(__clang__)
                    auto *self = static_cast<TClass *>(this);
                    #elif defined(_MSC_VER)
                    // MSVC C2240 bug workaround
                    auto *self = dynamic_cast<TClass *>(this);
                    #else
                        #error Compiler not supported
                    #endif

                    return (self->*method)();
                };

            return wrapperFunc;
        }

    private:
        Luau &_context;
        std::string _objectName;
        
        LuauMethodMap _methods;
        bool _sealed{false};
    };
}
