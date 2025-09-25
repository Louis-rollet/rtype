#pragma once

#include <bboc/engine/game/Game.hpp>

#include "bboc/engine/subsystem/network/NetworkSubsystem.hpp"

#include "bboc/engine/subsystem/network/event/NetworkClientConnectedEvent.hpp"
#include "bboc/engine/subsystem/network/event/NetworkClientDisconnectedEvent.hpp"

#include "bboc/engine/subsystem/physics/PhysicsSubsystem.hpp"

#include "bboc/engine/subsystem/physics/event/CollisionEvent.hpp"

#include "bboc/engine/Engine.hpp"
#include "bboc/engine/util/UID.hpp"

#include "bboc/game/rtype/world/WorldOne.hpp"
#include "bboc/game/rtype/world/WorldTwo.hpp"

#include "bboc/game/rtype/player/Lives.hpp"
#include "bboc/game/rtype/player/Player.hpp"

#include "bboc/game/rtype/event/ChangeWorldEvent.hpp"

namespace RType {
    class RType : public BBOC::Game {
    public:
        RType();

        void initialize() override;

        void changeWorldEvent(const ChangeWorldEvent &event);

        #if defined(BBOC_SERVER)
        void updateState(double delta) override;

        void createPlayer(const BBOC::NetworkClientConnectedEvent &event);
        void deletePlayer(const BBOC::NetworkClientDisconnectedEvent &event);

        std::map<size_t, std::weak_ptr<Player>> & getPlayers() {
            return _players;
        }
        #endif
        void end() override;

    private:
        #if defined(BBOC_SERVER)
        std::vector<std::weak_ptr<BBOC::World>> _worlds;
        int _worldIndex{0};
        std::map<size_t, std::weak_ptr<Player>> _players;
        #endif

        double _delta{0.};
        std::weak_ptr<Lives> _lives_gc;
    };
}
