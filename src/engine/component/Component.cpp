#include "bboc/engine/component/Component.hpp"

namespace BBOC {
    void Component::enable() {
        this->_enabled = true;
    }

    void Component::disable() {
        this->_enabled = false;
    }
}
