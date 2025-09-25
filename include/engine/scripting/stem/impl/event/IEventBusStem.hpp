#pragma once

#include "bboc/engine/scripting/stem/ILuauStem.hpp"

#include "bboc/engine/event/EventBus.hpp"

namespace BBOC {
    class IEventBusStem : virtual public ILuauStem {
    public:
        virtual ~IEventBusStem() = default;

    public:
        virtual EventBus * getEventBus() = 0;
    };
};
