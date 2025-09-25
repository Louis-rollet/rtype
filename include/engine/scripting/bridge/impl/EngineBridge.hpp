#pragma once

#include "bboc/engine/scripting/Luau.hpp"
#include "bboc/engine/scripting/bridge/LuauBridge.hpp"

namespace BBOC {
    class EngineBridge : public LuauBridge<EngineBridge> {
    private:
        static constexpr char EVENT_BUSES_FIELD[] = "_eventBuses";

        static constexpr char EVENT_BUSES_ENGINE_NAME[] = "engine";

    public:
        EngineBridge(Luau &context);

    private:
        void __setup__() override;

        int isServer();
        int isClient();

        int server();
        int client();

        int getGame();
        int getEventBus();
    };
}
