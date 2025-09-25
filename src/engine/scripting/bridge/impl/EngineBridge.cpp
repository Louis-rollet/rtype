#include "bboc/engine/scripting/bridge/impl/EngineBridge.hpp"

#include "bboc/engine/scripting/stem/impl/game/GameStem.hpp"
#include "bboc/engine/scripting/stem/impl/event/EventBusStem.hpp"

#include "bboc/engine/scripting/LuauArgChecker.hpp"

#include "bboc/engine/Engine.hpp"

#include <format>

namespace BBOC {
    EngineBridge::EngineBridge(Luau &context) :
        LuauBridge(context, "engine") {
        this->map("isServer", &EngineBridge::isServer);
        this->map("isClient", &EngineBridge::isClient);
        this->map("server", &EngineBridge::server);
        this->map("client", &EngineBridge::client);

        this->map("getGame", &EngineBridge::getGame);
        this->map("getEventBus", &EngineBridge::getEventBus);
     
        this->seal();
    }

    void EngineBridge::__setup__() {
        this->LuauBridge::__setup__();

        this->l().createTable(0, 0);

        EventBusStem *engineEventBus = makeInstance<EventBusStem>(this->l(), "EventBus", 0);
        engineEventBus->setEventBus(&BBOC::engine->getEventBus());
        this->l().setField(-2, EngineBridge::EVENT_BUSES_ENGINE_NAME);
        
        this->l().setField(-2, EngineBridge::EVENT_BUSES_FIELD);
    }

    int EngineBridge::isServer() {
        BBOC_LUAU_ARGCHECK(EngineBridge);

        constexpr bool isServer =
        #if defined(BBOC_SERVER)
            true;
        #else
            false;
        #endif

        this->l().pushBoolean(isServer);
        return 1;
    }

    int EngineBridge::isClient() {
        BBOC_LUAU_ARGCHECK(EngineBridge);

        constexpr bool isClient =
        #if defined(BBOC_CLIENT)
            true;
        #else
            false;
        #endif

        this->l().pushBoolean(isClient);
        return 1;
    }

    int EngineBridge::server() {
        BBOC_LUAU_ARGCHECK(EngineBridge, LuauFunction);

        #if defined(BBOC_SERVER)
        int preTopCall = this->l().getTop();

        this->l().pushValue(1);
        this->l().call(0);
        
        return this->l().getTop() - preTopCall;
        #else
        return 0;
        #endif
    }

    int EngineBridge::client() {
        BBOC_LUAU_ARGCHECK(EngineBridge, LuauFunction);

        #if defined(BBOC_CLIENT)
        int preTopCall = this->l().getTop();

        this->l().pushValue(1);
        this->l().call(0);

        return this->l().getTop() - preTopCall;
        #else
        return 0;
        #endif
    }

    int EngineBridge::getGame() {
        BBOC_LUAU_ARGCHECK(EngineBridge);

        std::shared_ptr<Game> game = BBOC::engine->getGame();

        GameStem *stem = makeInstance<GameStem>(this->l(), "Game", 0);
        stem->setGame(std::move(game));
        return 1;
    }

    int EngineBridge::getEventBus() {
        std::string_view busName;
        SubsystemManager &subsystemManager = BBOC::engine->getSubsystemManager();

        switch (this->l().getTop()) {
            case 1: {
                busName = EngineBridge::EVENT_BUSES_ENGINE_NAME;
                break;
            }
            case 2: {
                auto values = BBOC_LUAU_ARGCHECK(EngineBridge, AnyType, std::string_view);
                busName = std::get<1>(values);
                break;
            }
            default: {
                this->l().error(std::format("No matching prototype for '{}'", __func__));
                return 0;
            }
        }

        this->l().getField(1, EngineBridge::EVENT_BUSES_FIELD);
        this->l().getField(-1, busName);

        bool stemExists = Detail::LuauTypeCheckerModel<LuauStem<EventBusStem> &>::checkType(this->l(), -1);

        if (busName != EngineBridge::EVENT_BUSES_ENGINE_NAME) {
            if (!stemExists && subsystemManager.has(busName)) {
                this->l().pop(1);
                
                std::shared_ptr<ISubsystem> subsystem = subsystemManager.get(busName);
                EventBusStem *stem = makeInstance<EventBusStem>(this->l(), "EventBus", 0);
                stem->setEventBus(&subsystem->getEventBus());

                this->l().pushValue(-1);
                this->l().setField(-3, busName);

                stemExists = true;
            } else if (stemExists && !subsystemManager.has(busName)) {
                this->l().pushNil();
                this->l().setField(-3, busName);
                this->l().pop(1);
                stemExists = false;
            }
        }

        if (!stemExists) {
            this->l().pop(1);
            this->l().error(std::format("Event bus for '{}' does not exist", busName));
            return 0;
        }

        this->l().remove(-2);
        return 1;
    }
}
