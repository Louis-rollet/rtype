#include "bboc/engine/subsystem/network/Server.hpp"

#include "bboc/engine/util/UID.hpp"

#include <spdlog/spdlog.h>

namespace BBOC {
    Server::Server(unsigned short port) : ReliableSocket(_socket),
            _socket(_ioContext, asio::ip::udp::endpoint(asio::ip::udp::v4(), port)),
            _recvBuffer(),
            _timer(_ioContext) {
        startReceive();
        startCleanup();
    }

    void Server::setClientConnectedCallback(BBOC::Server::ClientCallback callback) {
        _clientConnectedCallback = std::move(callback);
    }

    void Server::setClientDisconnectedCallback(BBOC::Server::ClientCallback callback) {
        _clientDisconnectedCallback = std::move(callback);
    }

    void Server::close() {
        this->cleanup();
        _socket.close();
        _ioContext.stop();
    }

    void Server::poll() {
        for (auto &client : _clients)
            if (client.second.valid)
                this->handleValidPackets(client.second);

        _ioContext.poll();
		this->flush();
    }

    void Server::startReceive() {
        _socket.async_receive_from(asio::buffer(_recvBuffer), _remoteEndpoint,
               [this](std::error_code ec, std::size_t bytesReceived) {
                   if (!ec && bytesReceived > 0) {
                       handleNewOrExistingClient(_remoteEndpoint);
                       Connection &connection = _clients[_remoteEndpoint];

                       connection.lastSeen = std::chrono::steady_clock::now();

                       rfl::Bytestring data(reinterpret_cast<std::byte *>(_recvBuffer.data()), bytesReceived);
                       this->handlePacket(connection, data);
                   } else if (ec) {
                       SPDLOG_ERROR("Error receiving data: {}", ec.message());
                   }

                   startReceive();
               });
    }

    void Server::startCleanup() {
        _timer.expires_after(std::chrono::seconds(static_cast<int64_t>(10)));
        _timer.async_wait([this](const std::error_code& ec) {
            if (!ec) {
                cleanupInactiveClients();
                startCleanup();
            }
        });
    }

    void Server::handleNewOrExistingClient(const asio::ip::udp::endpoint &client) {
        auto now = std::chrono::steady_clock::now();
        auto it = _clients.find(client);

        if (it == _clients.end()) {
            Connection newClient{client, now, randomUID(), false};
            _clients[client] = newClient;

            if (_clientConnectedCallback) {
                _clientConnectedCallback(newClient);
            }
            SPDLOG_INFO("New client connected: {}:{}", client.address().to_string(), client.port());
        } else {
            it->second.lastSeen = now;
        }
    }

    void Server::cleanupInactiveClients() {
        auto now = std::chrono::steady_clock::now();
        auto timeout = std::chrono::seconds(static_cast<int64_t>(30));

        std::vector<Connection> toRemove;

        for (auto it = _clients.begin(); it != _clients.end(); it++) {
            if (!it->second.valid || now - it->second.lastSeen > timeout) {
                toRemove.push_back(std::move(it->second));
            }
        }

        for (const auto &client : toRemove) {
            removeConnection(client);
        }
    }

    void Server::removeConnection(const BBOC::Connection &connection) {
        SPDLOG_INFO("Client disconnected: {}:{}", connection.endpoint.address().to_string(), connection.endpoint.port());
        if (_clientDisconnectedCallback && connection.valid) {
            _clientDisconnectedCallback(connection);
        }
        this->removeClient(connection);
        _clients.erase(connection.endpoint);
    }
}
