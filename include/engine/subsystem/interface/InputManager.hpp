#pragma once

#include "bboc/engine/event/EventBus.hpp"
#include "bboc/engine/subsystem/network/event/NetworkInputKeyPressedEvent.hpp"
#include "bboc/engine/subsystem/network/event/NetworkInputKeyReleasedEvent.hpp"
#include "bboc/engine/subsystem/network/event/NetworkJoystickMoveEvent.hpp"
#include "bboc/engine/event/EngineStartEvent.hpp"
#include "bboc/engine/event/EngineStopEvent.hpp"
#include <map>
#include <string>
#include <utility>

namespace BBOC {
    class InputManager {
    public:
        InputManager();
        ~InputManager();

        void initialize(const EngineStartEvent &event);
        void unsubscribe(const EngineStopEvent &event);
        void handleKeyPress(const NetworkInputKeyPressedEvent &event);
        void handleKeyRelease(const NetworkInputKeyReleasedEvent &event);
        void handleJoystickMove(const NetworkJoystickMoveEvent &event);
        void setKeyBindings(std::map<int, std::string> keyBindings);

    private:
        std::map<int, std::string> _keyBindings;
    };
}
