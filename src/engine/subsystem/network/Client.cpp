#include "bboc/engine/subsystem/network/Client.hpp"

namespace BBOC {
    Client::Client(const std::string &serverAddress, unsigned short serverPort) : ReliableSocket(_socket),
        _ioContext(),
        _socket(_ioContext),
        _serverConnection(asio::ip::udp::endpoint(asio::ip::make_address(serverAddress), serverPort), std::chrono::steady_clock::now(), 0, true),
        _recvBuffer(),
        _timer(_ioContext) {
        _socket.open(asio::ip::udp::v4());
        _serverConnection.lastSeen = std::chrono::steady_clock::now();
        startReceive();
        startCheckConnection();
    }

    void Client::setOnDisconnectCallback(std::function<void()> callback) {
        _onDisconnectCallback = std::move(callback);
    }

    void Client::close() {
        _socket.close();
        _ioContext.stop();
    }

    void Client::poll() {
        _ioContext.poll();
		this->flush();
    }

    void Client::startReceive() {
        _socket.async_receive_from(asio::buffer(_recvBuffer), _serverConnection.endpoint,
               [this](std::error_code ec, std::size_t bytesReceived) {
                   if (!ec && bytesReceived > 0) {
                       _serverConnection.lastSeen = std::chrono::steady_clock::now();

                       rfl::Bytestring data(reinterpret_cast<std::byte *>(_recvBuffer.data()), bytesReceived);
                       this->handlePacket(_serverConnection, data);
                   } else if (ec) {
                       std::cerr << "Receive error: " << ec.message() << '\n';
                   }
                   startReceive();
               });
    }

    void Client::startCheckConnection() {
        _timer.expires_after(std::chrono::seconds(static_cast<int64_t>(5)));
        _timer.async_wait([this](std::error_code ec) {
            if (!ec) {
                auto now = std::chrono::steady_clock::now();
                auto timeout = std::chrono::seconds(static_cast<int64_t>(15));
                if (now - _serverConnection.lastSeen > timeout) {
                    std::cerr << "Connection to server lost.\n";
                    if (_onDisconnectCallback) {
                        _onDisconnectCallback();
                    }
                } else {
                    startCheckConnection();
                }
            }
        });
    }
}
