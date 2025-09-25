#include "bboc/engine/subsystem/network/NetworkSubsystem.hpp"

#include "bboc/engine/game/event/ActorAddedEvent.hpp"
#include "bboc/engine/game/event/ActorDeletedEvent.hpp"
#include "bboc/engine/subsystem/network/dto/client/ClientConnectionDto.hpp"
#include "bboc/engine/subsystem/network/dto/client/ClientDisconnectionDto.hpp"

#include "bboc/engine/subsystem/network/dto/meta/PingDto.hpp"

#include "bboc/engine/subsystem/network/event/NetworkInputKeyPressedEvent.hpp"
#include "bboc/engine/subsystem/network/event/NetworkInputKeyReleasedEvent.hpp"
#include "bboc/engine/subsystem/network/event/NetworkJoystickMoveEvent.hpp"
#include "bboc/engine/subsystem/network/event/NetworkClientConnectedEvent.hpp"
#include "bboc/engine/subsystem/network/event/NetworkClientDisconnectedEvent.hpp"

#include "bboc/engine/subsystem/network/component/RawSerializableObject.hpp"

namespace BBOC
{
    NetworkSubsystem::NetworkSubsystem() :
        Subsystem("network"),
    #if defined(BBOC_CLIENT)
        _client(Client(BBOC::engine->getArguments().ip, BBOC::engine->getArguments().port))
    #elif defined(BBOC_SERVER)
        _server(Server(BBOC::engine->getArguments().port))
    #endif
    {
        this->_refreshRate = 1000 / BBOC::engine->getArguments().refreshRate;

        ReliableSocket &socket = this->getSocket();

        // Register packets to calculate packet type index
        socket.registerPacket<ClientConnectionDto>();
        socket.registerPacket<ClientDisconnectionDto>();
        socket.registerPacket<ClientInputPressedDto>();
        socket.registerPacket<ClientInputReleasedDto>();
        socket.registerPacket<ClientJoystickMoveDto>();

        socket.setPacketIndex(100);
        socket.registerPacket<ServerUpdateActorDto>();
        socket.registerPacket<ServerRemoveActorDto>();
        socket.registerPacket<ServerUpdateCameraDto>();
        socket.registerPacket<ServerChangeWorldDto>();
        socket.registerPacket<ServerGameSynchronizeDto>();

        socket.setPacketIndex(200);
        socket.registerPacket<PingDto>();
        socket.registerPacket<MissingPacketDto>();

        // Register safe packets
        socket.registerSafePacket<ClientConnectionDto>();
        socket.registerSafePacket<ClientInputPressedDto>();
        socket.registerSafePacket<ClientInputReleasedDto>();

        socket.registerSafePacket<ServerRemoveActorDto>();
        socket.registerSafePacket<ServerChangeWorldDto>();

        socket.registerListener(&socket, &ReliableSocket::handleMissingPackets);

    #if defined(BBOC_CLIENT)
        BBOC::engine->getEventBus()
            .subscribe<EngineStopEvent>(this, &NetworkSubsystem::handleClose);

        std::shared_ptr<InterfaceSubsystem> interfaceSubsystem = BBOC::engine->getSubsystem<InterfaceSubsystem>();
        interfaceSubsystem->getEventBus()
            .subscribe<InterfaceKeyPressEvent>(this, &NetworkSubsystem::handleKeyPress);
        interfaceSubsystem->getEventBus()
            .subscribe<InterfaceKeyReleaseEvent>(this, &NetworkSubsystem::handleKeyReleased);
        interfaceSubsystem->getEventBus()
            .subscribe<InterfaceJoystickMoveEvent>(this, &NetworkSubsystem::handleJoystickMove);

        _client.registerListener<ServerUpdateActorDto>(this, &NetworkSubsystem::updateActor);
        _client.registerListener<ServerRemoveActorDto>(this, &NetworkSubsystem::removeActor);
        _client.registerListener<ServerUpdateCameraDto>(this, &NetworkSubsystem::updateCamera);
        _client.registerListener<ServerGameSynchronizeDto>(this, &NetworkSubsystem::updateGame);
        _client.registerListener<ServerChangeWorldDto>(this, &NetworkSubsystem::updateWorld);
        _client.sendToServer<ClientConnectionDto>(ClientConnectionDto{});
    #elif defined(BBOC_SERVER)
        _server.setClientDisconnectedCallback([this](const Connection &connection) {
            this->fetchClientDisconnection(connection);
        });

        _server.registerListener<ClientInputPressedDto>(this, &NetworkSubsystem::fetchInputPressedPacket);
        _server.registerListener<ClientInputReleasedDto>(this, &NetworkSubsystem::fetchInputReleasedPacket);
        _server.registerListener<ClientJoystickMoveDto>(this, &NetworkSubsystem::fetchJoystickMovePacket);
        _server.registerListener<ClientConnectionDto>([this](const ClientConnectionDto *, Connection &connection) {
            this->fetchClientConnection(connection);
        });
        _server.registerListener<ClientDisconnectionDto>([this]([[maybe_unused]] const ClientDisconnectionDto *, Connection &connection) {
            _server.removeConnection(connection);
        });

        BBOC::engine->getEventBus().subscribe<ActorDeletedEvent>(this, &NetworkSubsystem::handleActorDeleted);
        BBOC::engine->getEventBus().subscribe<WorldChangeEvent>(this, &NetworkSubsystem::handleWorldChange);
    #endif
    };

    NetworkSubsystem::~NetworkSubsystem() {
    #if defined(BBOC_CLIENT)
        engine->getEventBus().unsubscribe(this);

        _client.close();
    #elif defined(BBOC_SERVER)
        _server.close();
    #endif
    }

    void NetworkSubsystem::postUpdate(double delta) {
        _refreshTimer += delta;
        if (_refreshTimer > _refreshRate) {
#if defined(BBOC_CLIENT)
            if (!_client.isConnected())
                _client.sendToServer(ClientConnectionDto{});
            else
                _client.sendToServer(PingDto{});
#elif defined(BBOC_SERVER)
            sendGameStatus();
#endif
            _refreshTimer -= _refreshRate;
        }

#if defined(BBOC_CLIENT)
        _client.poll();
#elif defined(BBOC_SERVER)
        _server.poll();
#endif
    }

    ReliableSocket &NetworkSubsystem::getSocket() {
    #if defined(BBOC_CLIENT)
        return _client;
    #elif defined(BBOC_SERVER)
        return _server;
    #endif
    }

    #if defined(BBOC_CLIENT)
    void NetworkSubsystem::handleKeyPress(const InterfaceKeyPressEvent &event) {
        _client.sendToServer(ClientInputPressedDto{event.keyCode});
    }

    void NetworkSubsystem::handleKeyReleased(const InterfaceKeyReleaseEvent &event) {
        _client.sendToServer(ClientInputReleasedDto{event.keyCode});
    }

    void NetworkSubsystem::handleJoystickMove(const InterfaceJoystickMoveEvent &event) {
        _client.sendToServer(ClientJoystickMoveDto{event.joystickId, event.axis, event.position});
    }

    void NetworkSubsystem::handleClose(const EngineStopEvent &) {
        _client.sendToServer(ClientDisconnectionDto{});
        _client.close();
    }

    void NetworkSubsystem::createActor(const ServerUpdateActorDto *dto, std::shared_ptr<World> &activeWorld) {
        std::shared_ptr<Actor> actor = std::shared_ptr<Actor>(engine->getActorFactory().createFromId(dto->actorType, dto->id));
        activeWorld->addActor(std::move(actor));
    }

    void NetworkSubsystem::updateActor(const ServerUpdateActorDto *dto, [[maybe_unused]] Connection &connection) {
        if (!engine->getGame()->hasWorld(dto->worldId))
            return;

        std::shared_ptr<World> activeWorld = engine->getGame()->getWorld(dto->worldId).lock();
        if (!activeWorld->hasActor(dto->id))
            createActor(dto, activeWorld);

        std::shared_ptr<Actor> actor = activeWorld->getActor(dto->id).lock();

        actor->setWorldPosition(Vector2d(dto->positionX, dto->positionY));
        actor->setScale(Vector2d(dto->scaleX, dto->scaleY));
        actor->setRotation(dto->rotation);
        actor->setFollowCamera(dto->followCamera);

        for (const auto &componentDto : dto->componentsData) {
            if (!actor->hasComponent(componentDto.id)) {
                std::shared_ptr<Component> component(
                        engine->getComponentFactory().createFromId(componentDto.componentType, componentDto.id));
                actor->addComponent(std::move(component));
            }

            std::shared_ptr<Component> component = actor->getComponent(componentDto.id);
            if (auto serializable = std::dynamic_pointer_cast<RawSerializableObject>(component)) {
                serializable->deserialize(componentDto.data.value());
            }
        }

        if (std::shared_ptr<RawSerializableObject> serializable = std::dynamic_pointer_cast<RawSerializableObject>(actor)) {
            serializable->deserialize(dto->actorData.value());
        }
    }

    void NetworkSubsystem::removeActor(const ServerRemoveActorDto *dto, [[maybe_unused]] Connection &connection) {
        if (!engine->getGame()->hasWorld(dto->worldId))
            return;

        std::shared_ptr<World> activeWorld = engine->getGame()->getWorld(dto->worldId).lock();
        activeWorld->deleteActor(dto->id);
    }

    void NetworkSubsystem::updateCamera(const ServerUpdateCameraDto *dto, [[maybe_unused]] Connection &connection) {
        if (!engine->getGame()->hasActiveWorld())
            return;
        std::shared_ptr<World> activeWorld = engine->getGame()->getActiveWorld().lock();
        activeWorld->getCamera().setPosition(Vector2d(dto->positionX, dto->positionY));
        activeWorld->getCamera().setSize(Vector2d(dto->sizeX, dto->sizeY));
    }

    void NetworkSubsystem::updateGame(const ServerGameSynchronizeDto *dto, [[maybe_unused]] Connection &connection) {
        handleWorld(dto->worldId, dto->worldType);

        if (auto serializable = std::dynamic_pointer_cast<RawSerializableObject>(engine->getGame())) {
            serializable->deserialize(dto->gameData);
        }

        if (!engine->getGame()->hasActiveWorld())
            return;

        if (std::shared_ptr<RawSerializableObject> serializable = std::dynamic_pointer_cast<RawSerializableObject>(engine->getGame()->getActiveWorld().lock())) {
            serializable->deserialize(dto->worldData);
        }
    }

    void NetworkSubsystem::updateWorld(const ServerChangeWorldDto *dto, [[maybe_unused]] Connection &connection) {
        handleWorld(dto->worldId, dto->worldType);
    }

    void NetworkSubsystem::handleWorld(UID worldId, UID worldType) {
        if (!engine->getGame()->hasWorld(worldId)) {
            std::shared_ptr<World> world = std::shared_ptr<World>(engine->getWorldFactory().createFromId(worldType, worldId));
            if (!world) {
                SPDLOG_ERROR("Failed to create the world with id: {}", worldId);
                return;
            }
            engine->getGame()->addWorld(std::move(world));
        }

        engine->getGame()->setActiveWorld(worldId);
    }
    #elif defined(BBOC_SERVER)
    void NetworkSubsystem::fetchInputPressedPacket(const ClientInputPressedDto *packet, Connection &connection)
    {
        this->getEventBus().emit(NetworkInputKeyPressedEvent(packet->key, connection));
    }

    void NetworkSubsystem::fetchInputReleasedPacket(const ClientInputReleasedDto *packet, Connection &connection)
    {
        this->getEventBus().emit(NetworkInputKeyReleasedEvent(packet->key, connection));
    }

    void NetworkSubsystem::fetchJoystickMovePacket(const ClientJoystickMoveDto *packet, Connection &connection)
    {
        this->getEventBus().emit(NetworkJoystickMoveEvent(packet->joystickId, packet->axis, packet->position, connection));
    }

    void NetworkSubsystem::fetchClientConnection(const Connection &connection)
    {
        this->getEventBus().emit(NetworkClientConnectedEvent(connection));

        sendGameStatus(connection);
    }

    void NetworkSubsystem::fetchClientDisconnection(const Connection &connection)
    {
        this->getEventBus().emit(NetworkClientDisconnectedEvent(connection));
    }

    void NetworkSubsystem::handleActorDeleted(const ActorDeletedEvent &event) {
        std::shared_ptr<World> world = engine->getGame()->getActiveWorld().lock();
        _server.broadcast(ServerRemoveActorDto{event.id, world->getUID()});
    }

    void NetworkSubsystem::handleWorldChange(const WorldChangeEvent &event) {
        std::shared_ptr<World> world = engine->getGame()->getWorld(event.worldId).lock();
        UID worldType;

        try {
            worldType = engine->getWorldFactory().getIdFromType(typeid(*world));
        } catch (const Factory<World>::Exception &e) {
            SPDLOG_ERROR("Failed to get the type of the actor: {}", e.what());
            return;
        }

        _server.broadcast(ServerChangeWorldDto{event.worldId, worldType});
    }

    void NetworkSubsystem::sendActorData(const std::shared_ptr<Actor> &actor, const std::shared_ptr<World> world,
                       std::optional<Connection> client) {
        if (!actor)
            return;
        UID actorType __attribute__((unused));

        try {
            actorType = 0;
        } catch (const Factory<Actor>::Exception &e) {
            SPDLOG_ERROR("Failed to get the type of the actor: {}", e.what());
            return;
        }

        std::vector<ServerUpdateComponentDto> componentsData;
        for (const auto &component : actor->getComponents<Component>()) {
            ServerUpdateComponentDto componentDto{
                component->getUID(),
                engine->getComponentFactory().getIdFromType(typeid(*component)),
                std::nullopt
            };

            if (auto serializable = std::dynamic_pointer_cast<RawSerializableObject>(component)) {
                componentDto.data = serializable->serialize();
            }

            componentsData.push_back(componentDto);
        }

        rfl::Bytestring actorData;
        if (auto serializable = std::dynamic_pointer_cast<RawSerializableObject>(actor)) {
            actorData = serializable->serialize();
        }

        ServerUpdateActorDto packet{
            actor->getUID(),
            world->getUID(),
            0,
            actor->getWorldPosition().x(),
            actor->getWorldPosition().y(),
            actor->getScale().x(),
            actor->getScale().y(),
            actor->getRotation(),
            actor->isFollowingCamera(),
            componentsData,
            actorData
        };

        if (client) {
            _server.sendTo(packet, client.value());
        } else {
            _server.broadcast(packet);
        }
    }

    void NetworkSubsystem::sendGameStatus(std::optional<Connection> client) {
        std::shared_ptr<Game> game = BBOC::engine->getGame();
        std::shared_ptr<World> activeWorld = game->getActiveWorld().lock();
        UID worldType;

        try {
            worldType = engine->getWorldFactory().getIdFromType(typeid(*activeWorld));
        } catch (const Factory<World>::Exception &e) {
            SPDLOG_ERROR("Failed to get the type of the world: {} ({})", e.what(), typeid(*activeWorld).hash_code());
            return;
        }

        Camera &camera = activeWorld->getCamera();
        ServerUpdateCameraDto cameraDto{camera.getPosition().x(), camera.getPosition().y(),
                                        camera.getSize().x(), camera.getSize().y()};

        if (client) {
            _server.sendTo(cameraDto, client.value());
        } else {
            _server.broadcast(cameraDto);
        }

        rfl::Bytestring gameData;
        if (auto serializable = std::dynamic_pointer_cast<RawSerializableObject>(game)) {
            gameData = serializable->serialize();
        }

        rfl::Bytestring worldData;
        if (auto serializable = std::dynamic_pointer_cast<RawSerializableObject>(activeWorld)) {
            worldData = serializable->serialize();
        }

        ServerGameSynchronizeDto gameDto{activeWorld->getUID(), worldType, gameData, worldData};

        if (client) {
            _server.sendTo(gameDto, client.value());
        } else {
            _server.broadcast(gameDto);
        }

        for (const auto &id : activeWorld->getActorOrder()) {
            std::shared_ptr<Actor> actor = activeWorld->getActor(id).lock();
            sendActorData(actor, activeWorld, client);
        }
    }
    #endif
} // BBOC
