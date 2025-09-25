#pragma once

#include "bboc/engine/scripting/stem/LuauStem.hpp"
#include "bboc/engine/scripting/stem/impl/component/IComponentStem.hpp"

#include "bboc/engine/component/Component.hpp"

#include <utility>

namespace BBOC {
    template<typename TClass>
    class ComponentStem : public LuauStem<TClass>, virtual public IComponentStem {
    public:
        ComponentStem(Luau &context, const std::string_view &name) :
            LuauStem<TClass>(context, name) {}

    protected:
        void __init__() override {
            this->__component__();

            if (!this->_component) {
                throw LuauBridgeException(
                    std::format(
                        "Component '{}' has not set its internal C++ representation in "
                        "__component__",
                        this->getTypeName()
                    )
                );
            }
        }

        void setComponent(std::shared_ptr<Component> &&component) { this->_component = std::move(component); }

        template<typename T, typename ...Args>
        void setComponent(Args &&...args) {
            this->_component = std::make_shared<T>(std::forward<Args>(args)...);
        }

    public:
        std::shared_ptr<Component> getComponent() override { return this->_component; }

        template<typename T>
        std::shared_ptr<T> getComponent() {
            return std::dynamic_pointer_cast<T>(this->_component);
        }

    private:
        std::shared_ptr<Component> _component;
    };
};
