#pragma once

#include <memory>

#include "bboc/engine/subsystem/network/dto/client/ClientInputPressedDto.hpp"
#include "bboc/engine/subsystem/network/dto/client/ClientInputReleasedDto.hpp"
#include "bboc/engine/subsystem/network/dto/client/ClientJoystickMoveDto.hpp"

#include "bboc/engine/subsystem/interface/InterfaceSubsystem.hpp"
#include "bboc/engine/subsystem/interface/event/InterfaceKeyPressEvent.hpp"
#include "bboc/engine/subsystem/interface/event/InterfaceKeyReleaseEvent.hpp"
#include "bboc/engine/subsystem/interface/event/InterfaceJoystickMoveEvent.hpp"
#include "bboc/engine/subsystem/interface/event/InterfaceCloseEvent.hpp"
#include "bboc/engine/game/event/WorldChangeEvent.hpp"

#include "bboc/engine/subsystem/network/dto/server/ServerUpdateActorDto.hpp"
#include "bboc/engine/subsystem/network/dto/server/ServerRemoveActorDto.hpp"
#include "bboc/engine/subsystem/network/dto/server/ServerUpdateCameraDto.hpp"
#include "bboc/engine/subsystem/network/dto/server/ServerGameSynchronizeDto.hpp"
#include "bboc/engine/subsystem/network/dto/server/ServerChangeWorldDto.hpp"

#include "bboc/engine/subsystem/network/Client.hpp"
#include "bboc/engine/subsystem/network/Server.hpp"
#include "bboc/engine/subsystem/Subsystem.hpp"

#include "bboc/engine/event/EngineStopEvent.hpp"

#include "bboc/engine/Engine.hpp"

namespace BBOC
{
    class NetworkSubsystem : public Subsystem
    {
    public:
        NetworkSubsystem();
        ~NetworkSubsystem();

        void postUpdate([[maybe_unused]] double delta) override;
        ReliableSocket &getSocket();

    private:
#if defined(BBOC_CLIENT)
        void handleKeyPress(const InterfaceKeyPressEvent &event);
        void handleKeyReleased(const InterfaceKeyReleaseEvent &event);
        void handleJoystickMove(const InterfaceJoystickMoveEvent &event);
        void handleClose(const EngineStopEvent &);

        void handleWorld(UID worldId, UID worldType);

        void createActor(const ServerUpdateActorDto *dto, std::shared_ptr<World> &activeWorld);
        void updateActor(const ServerUpdateActorDto *dto, [[maybe_unused]] Connection &connection);
        void removeActor(const ServerRemoveActorDto *dto, [[maybe_unused]] Connection &connection);
        void updateCamera(const ServerUpdateCameraDto *dto, [[maybe_unused]] Connection &connection);
        void updateGame(const ServerGameSynchronizeDto *dto, [[maybe_unused]] Connection &connection);
        void updateWorld(const ServerChangeWorldDto *dto, [[maybe_unused]] Connection &connection);
#elif defined(BBOC_SERVER)
        void fetchInputPressedPacket(const ClientInputPressedDto *packet, Connection &connection);
        void fetchInputReleasedPacket(const ClientInputReleasedDto *packet, Connection &connection);
        void fetchJoystickMovePacket(const ClientJoystickMoveDto *packet, Connection &connection);
        void fetchClientConnection(const Connection &connection);
        void fetchClientDisconnection(const Connection &connection);
        void handleActorDeleted(const ActorDeletedEvent &event);
        void handleWorldChange(const WorldChangeEvent &event);

        void sendActorData(const std::shared_ptr<Actor> &actor, const std::shared_ptr<World> world,
                           std::optional<Connection> client = std::nullopt);
        void sendGameStatus(std::optional<Connection> client = std::nullopt);
#endif

    private:
        double _refreshTimer{0};
        double _refreshRate{1};

#if defined(BBOC_CLIENT)
        Client _client;
#elif defined(BBOC_SERVER)
        Server _server;
#endif
    };
} // BBOC
