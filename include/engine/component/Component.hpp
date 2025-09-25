#pragma once

#include <type_traits>
#include <memory>

#include "bboc/engine/util/UID.hpp"

namespace BBOC {
    class Actor;

    class Component {
    public:
        Component() = default;
        Component(UID id) : _id(id) {}
        virtual ~Component() = default;

        void enable();
        void disable();
        bool isEnabled() const { return this->_enabled; }

        UID getUID() const { return this->_id; }

        virtual void update(std::shared_ptr<Actor> /* actor */, double /* delta */) {}

    private:
        bool _enabled{true};
        UID _id = randomUID();
    };

    template<typename T>
    using ComponentLike = std::enable_if_t<std::is_base_of_v<Component, T>, T>;
}
