#pragma once

#include <map>
#include <asio.hpp>

#include "bboc/engine/subsystem/network/PacketManager.hpp"
#include "bboc/engine/subsystem/network/ReliableClient.hpp"
#include "bboc/engine/subsystem/network/dto/meta/MissingPacketDto.hpp"

namespace BBOC {
    class ReliableSocket {
    public:
        ReliableSocket(asio::ip::udp::socket &socket);

        void sendPacket(const Connection &connection, const Packet &packet);

        template<class T>
        void sendPacket(const Connection &connection, const T &packet) {
            std::vector<BBOC::Packet> data = this->_packetManager.serializePacket<T>(packet);
            for (const BBOC::Packet &fragment : data)
                this->sendPacket(connection, fragment);
        }

        template<class T>
        std::vector<Packet> serializePacket(const T &packet) {
            return this->_packetManager.serializePacket<T>(packet);
        }

        void handlePacket(Connection &connection, const rfl::Bytestring &data);
        void handlePacket(Connection &connection, Packet &packet);
        void handleValidPackets(Connection &connection);

        template<class T>
        void registerListener(PacketManager::TListener<T> listener) {
            _packetManager.registerListener<T>(listener);
        }

        template<typename T, typename U>
        void registerListener(U *self, PacketManager::TMethod<T, U> method) {
            _packetManager.registerListener<T, U>(self, method);
        }

        template<class T>
        void registerPacket() {
            _packetManager.registerPacket<T>();
        }

        void setPacketIndex(std::uint32_t index) {
            _packetManager.setPacketIndex(index);
        }

        template<class T>
        void registerSafePacket() {
            _packetManager.registerSafePacket<T>();
        }

        bool isConnected(const Connection &connection) const;

        void removeClient(const Connection &connection);
        void cleanup();
        void flush();

        void update(Connection &connection);

        void handleMissingPackets(const MissingPacketDto *dto, Connection &connection);

    private:
        MissingPacketDto createMissingPacketDto(const Connection &connection);

        rfl::Bytestring reassemblePacket(const std::vector<std::optional<Packet>> &packets);
        std::size_t countValidPackets(const std::vector<std::optional<Packet>> &packets);

    private:
        std::map<asio::ip::udp::endpoint, ReliableClient> _clients;
        asio::ip::udp::socket &_socket;

        PacketManager _packetManager;
    };
} // BBOC
