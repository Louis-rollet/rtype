#pragma once

#include "bboc/engine/scripting/Luau.hpp"
#include "bboc/engine/scripting/LuauObjectManager.hpp"

#include "bboc/engine/scripting/engine/EventTranslator.hpp"

namespace BBOC {
    class EngineLuau : public Luau {
    public:
        EngineLuau();
        virtual ~EngineLuau() = default;

        LuauObjectManager & getObjectManager();
        const LuauObjectManager & getObjectManager() const;

        EventTranslator & getEventTranslator();
        const EventTranslator & getEventTranslator() const;

    private:
        LuauObjectManager _objectManager;
        EventTranslator _eventTranslator;
    };
}
