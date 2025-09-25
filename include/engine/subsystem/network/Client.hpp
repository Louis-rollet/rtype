#pragma once

#include <asio.hpp>

#include <string>
#include <array>
#include <functional>

#include "bboc/engine/subsystem/network/ReliableSocket.hpp"

namespace BBOC {
    class Client : public ReliableSocket {
    public:
        using ClientCallback = std::function<void(const Connection&)>;

        Client(const std::string& serverAddress, unsigned short serverPort);

        template<class T>
        void sendToServer(T &packet) {
            this->sendPacket<T>(_serverConnection, packet);
        }

        template<class T>
        void sendToServer(T packet) {
            this->sendPacket<T>(_serverConnection, packet);
        }

        bool isConnected() const {
            return this->ReliableSocket::isConnected(_serverConnection);
        }

        void setOnDisconnectCallback(std::function<void()> callback);
        void interrupt();
        void close();
        void poll();

    private:
        void startReceive();
        void startCheckConnection();

        asio::io_context _ioContext;
        asio::ip::udp::socket _socket;
        Connection _serverConnection;
        std::array<char, 1500> _recvBuffer;
        asio::steady_timer _timer;
        std::function<void()> _onDisconnectCallback;
    };
}
