#include "bboc/engine/subsystem/interface/InputManager.hpp"
#include "bboc/engine/subsystem/network/NetworkSubsystem.hpp"
#include "bboc/engine/subsystem/interface/event/InterfaceActionPressEvent.hpp"
#include "bboc/engine/subsystem/interface/event/InterfaceActionReleaseEvent.hpp"
#include "bboc/engine/Engine.hpp"

namespace BBOC {
    InputManager::InputManager() {
        #if defined(BBOC_SERVER)
        engine->getEventBus().subscribe<EngineStartEvent>(this, &InputManager::initialize);
        engine->getEventBus().subscribe<EngineStopEvent>(this, &InputManager::unsubscribe);
        #endif
    }

    InputManager::~InputManager() {
        #if defined(BBOC_SERVER)
        engine->getEventBus().unsubscribe(this);
        #endif
    }

    void InputManager::initialize([[maybe_unused]] const EngineStartEvent &event) {
        auto &NetworkSubsystemEventBus = engine->getSubsystem<NetworkSubsystem>()->getEventBus();
        NetworkSubsystemEventBus.subscribe<NetworkInputKeyPressedEvent>(this, &InputManager::handleKeyPress);
        NetworkSubsystemEventBus.subscribe<NetworkInputKeyReleasedEvent>(this, &InputManager::handleKeyRelease);
        NetworkSubsystemEventBus.subscribe<NetworkJoystickMoveEvent>(this, &InputManager::handleJoystickMove);

        // temp default key bindings ZQSD A :
        std::map<int, std::string> keyBindings;
        keyBindings[25] = "move_up";
        keyBindings[3] = "move_right";
        keyBindings[18] = "move_down";
        keyBindings[16] = "move_left";
        keyBindings[0] = "shoot";
        keyBindings[4] = "alternative_shoot";

        // Xcontroller key bindings :
        keyBindings[1000] = "shoot";
        keyBindings[1001] = "shoot";
        keyBindings[1002] = "alternative_shoot";
        keyBindings[1003] = "alternative_shoot";
        setKeyBindings(keyBindings);
    }

    void InputManager::unsubscribe([[maybe_unused]] const EngineStopEvent &event) {
        engine->getSubsystem<NetworkSubsystem>()->getEventBus().unsubscribe(this);
    }

    void InputManager::setKeyBindings(std::map<int, std::string> keyBindings) {
        _keyBindings = keyBindings;
    }

    void InputManager::handleKeyPress(const NetworkInputKeyPressedEvent &event) {
        for (const auto& binding : _keyBindings) {
            if (binding.first == event.keyCode) {
                engine->getEventBus().emit<InterfaceActionPressEvent>(binding.second, event.connection);
                break;
            }
        }
    }

    void InputManager::handleKeyRelease(const NetworkInputKeyReleasedEvent &event) {
        for (const auto& binding : _keyBindings) {
            if (binding.first == event.keyCode) {
                engine->getEventBus().emit<InterfaceActionReleaseEvent>(binding.second, event.connection);
                break;
            }
        }
    }

    void InputManager::handleJoystickMove(const NetworkJoystickMoveEvent &event) {
        const int AXIS_Y = 1;
        const int AXIS_X = 0;
        const int RT = 2;
        const int LT = 3;
        const int TRESHOLD = 30;
        SPDLOG_TRACE("Joystick {} moved: {}", event.axis, event.position);
        if (event.axis == AXIS_Y) { // Y axis
            if (event.position < -TRESHOLD) {
                engine->getEventBus().emit<InterfaceActionPressEvent>("move_up", event.connection);
            } else if (event.position > TRESHOLD) {
                engine->getEventBus().emit<InterfaceActionPressEvent>("move_down", event.connection);
            } else {
                engine->getEventBus().emit<InterfaceActionReleaseEvent>("move_up", event.connection);
                engine->getEventBus().emit<InterfaceActionReleaseEvent>("move_down", event.connection);
            }
        }
        if (event.axis == AXIS_X) { // X axis
            if (event.position < -TRESHOLD) {
                engine->getEventBus().emit<InterfaceActionPressEvent>("move_left", event.connection);
            } else if (event.position > TRESHOLD) {
                engine->getEventBus().emit<InterfaceActionPressEvent>("move_right", event.connection);
            } else {
                engine->getEventBus().emit<InterfaceActionReleaseEvent>("move_left", event.connection);
                engine->getEventBus().emit<InterfaceActionReleaseEvent>("move_right", event.connection);
            }
        }
        if (event.axis == RT) {
            if (event.position > TRESHOLD) {
                engine->getEventBus().emit<InterfaceActionPressEvent>("shoot", event.connection);
            } else {
                engine->getEventBus().emit<InterfaceActionReleaseEvent>("shoot", event.connection);
            }
        }
        if (event.axis == LT) {
            if (event.position > TRESHOLD) {
                engine->getEventBus().emit<InterfaceActionPressEvent>("alternative_shoot", event.connection);
            } else {
                engine->getEventBus().emit<InterfaceActionReleaseEvent>("alternative_shoot", event.connection);
            }
        }
    }
}
