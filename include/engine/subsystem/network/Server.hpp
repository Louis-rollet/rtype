#pragma once

#include <functional>
#include <unordered_map>

#include <asio.hpp>

#include "bboc/engine/subsystem/network/PacketManager.hpp"
#include "bboc/engine/subsystem/network/ReliableSocket.hpp"

namespace BBOC {
    class Server : public ReliableSocket {
    public:
        using ClientCallback = std::function<void(const Connection&)>;

        explicit Server(unsigned short port);

        template<class T>
        void sendTo(T packet, const Connection &connection, bool ignoreUnauthorized = true) {
            if (!connection.valid && ignoreUnauthorized)
                return;
            this->sendPacket<T>(connection, packet);
        }

        template<class T>
        void broadcast(T packet, bool ignoreUnauthorized = true) {
            if (_clients.empty())
                return;

            std::vector<Packet> fragmentedPackets = this->serializePacket(packet);

            for (const auto& [_, client] : _clients) {
                if (!client.valid && ignoreUnauthorized)
                    continue;

                for (const Packet &fragmentedPacket : fragmentedPackets)
                    this->sendPacket(client, fragmentedPacket);
            }
        }

        void setClientConnectedCallback(ClientCallback callback);
        void setClientDisconnectedCallback(ClientCallback callback);
        void removeConnection(const Connection& connection);
        void close();
        void poll();

    private:
        void startReceive();
        void startCleanup();

        void handleNewOrExistingClient(const asio::ip::udp::endpoint& client);
        void cleanupInactiveClients();

        asio::io_context _ioContext;
        asio::ip::udp::socket _socket;
        asio::ip::udp::endpoint _remoteEndpoint;
        std::array<char, 1500> _recvBuffer;
        std::unordered_map<asio::ip::udp::endpoint, Connection> _clients;
        ClientCallback _clientConnectedCallback;
        ClientCallback _clientDisconnectedCallback;
        asio::steady_timer _timer;
    };
}
