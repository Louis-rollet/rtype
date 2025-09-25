#include "bboc/engine/subsystem/network/ReliableSocket.hpp"
#include "bboc/engine/subsystem/network/dto/client/ClientDisconnectionDto.hpp"

namespace BBOC {
    ReliableSocket::ReliableSocket(asio::ip::udp::socket &socket) : _socket(socket) {}

    void ReliableSocket::sendPacket(const Connection &connection, const Packet &packet) {
        auto &client = this->_clients[connection.endpoint];

        if (packet.order >= 0) {
            if (!client.sentPackets.contains(packet.order)) {
                std::vector<std::optional<Packet>> packets;
                packets.resize(packet.count, std::nullopt);
                client.sentPackets.emplace(packet.order, packets);
            }

            std::vector<std::optional<Packet>> &packets = client.sentPackets[packet.order];
            packets[packet.index] = packet;
        }

        this->_packetManager.sendFragmentedPacket(this->_socket, connection.endpoint, packet);
    }

    void ReliableSocket::handleMissingPackets(const MissingPacketDto *dto, Connection &connection) {
        auto &client = this->_clients[connection.endpoint];

        std::map<std::int32_t, std::vector<std::optional<Packet>>> notReliableSockets;

        for (const auto &packet : dto->missingPackets) {
            if (!client.sentPackets.contains(packet.packetId))
                continue;

            std::vector<std::optional<Packet>> &packets = client.sentPackets[packet.packetId];

            for (const auto &fragment : packets) {
                if (fragment->index != packet.fragmentId && packet.fragmentId != -1)
                    continue;

                std::optional<Packet> &missingPacket = packets[fragment->index];
                this->sendPacket(connection, missingPacket.value());

                if (!notReliableSockets.contains(packet.packetId))
                    notReliableSockets.emplace(packet.packetId, std::vector<std::optional<Packet>>());
                notReliableSockets[packet.packetId].push_back(fragment);
                break;
            }
        }

        for (const auto &sentPacket : client.sentPackets) {
            if (sentPacket.first <= (std::int32_t) dto->lastReceivedPacket)
                continue;

            notReliableSockets.emplace(sentPacket.first, sentPacket.second);
        }

        std::swap(client.sentPackets, notReliableSockets);
    }

    void ReliableSocket::handlePacket(Connection &connection, const rfl::Bytestring &data) {
        auto packet = rfl::bson::read<Packet>(reinterpret_cast<const char *>(data.data()), data.size());
        if (!packet)
            return;

        this->handlePacket(connection, packet.value());
    }

    void ReliableSocket::handlePacket(Connection &connection, Packet &packet) {
        ReliableClient &client = this->_clients[connection.endpoint];
        client.connected = true;

        if (packet.order > 0 && packet.order < client.lastReceivedPacket &&
            !client.missingPackets.contains(packet.order))
            return;

        if (!client.pendingPackets.contains(packet.order)) {
            std::vector<std::optional<Packet>> packets;
            packets.resize(packet.count, std::nullopt);
            client.pendingPackets.emplace(packet.order, packets);
        }

        std::vector<std::optional<Packet>> &packets = client.pendingPackets[packet.order];
        packets[packet.index] = packet;
        handleValidPackets(connection);

        if (packet.order < 0)
            return;

        if (packet.order > client.lastReceivedPacket) {
            for (std::int32_t i = client.lastReceivedPacket + 1; i < packet.order; i++) {
                if (!client.missingPackets.contains(i))
                    client.missingPackets.emplace(i, std::set<std::int32_t>());
                client.missingPackets[i].insert(-1);
            }

            std::vector<std::optional<Packet>> &fragmentIds = client.pendingPackets[packet.order];
            for (int i = 0; i < packet.index; i++) {
                if (fragmentIds[i].has_value())
                    continue;

                if (!client.missingPackets.contains(i))
                    client.missingPackets.emplace(i, std::set<std::int32_t>());

                if (client.missingPackets[packet.order].contains(-1) || client.missingPackets[packet.order].contains(packet.order))
                    continue;

                client.missingPackets[packet.order].insert(i);
            }

            client.lastReceivedPacket = packet.order;
        } else if (client.missingPackets.contains(packet.order)) {
            std::set<std::int32_t> &missingFragments = client.missingPackets[packet.order];

            if (missingFragments.contains(-1)) {
                missingFragments.erase(-1);
                for (int i = 0; i < packet.count; i++) {
                    if (i == packet.index)
                        continue;

                    missingFragments.insert(i);
                }
            }
            missingFragments.erase(packet.index);

            if (missingFragments.empty())
                client.missingPackets.erase(packet.order);
        }
        update(connection);
    }

    void ReliableSocket::handleValidPackets(Connection &connection) {
        if (!this->_clients.contains(connection.endpoint))
            return;

        ReliableClient &client = this->_clients[connection.endpoint];
        std::vector<std::int32_t> toRemove;

        for (const auto &[order, packets] : client.pendingPackets) {
            if (packets.empty()) {
                toRemove.push_back(order);
                continue;
            }

            Packet packet = packets[0].value();
            if (order != client.lastHandledPacket + 1 && order > 0 && client.lastHandledPacket != -1)
                continue;

            if (order > 0)
                client.lastHandledPacket = order;

            rfl::Bytestring reassembledPacket = reassemblePacket(packets);
            rfl::Bytestring decompressedData = _packetManager.decompressData(reassembledPacket);

            if (!connection.valid && packet.type != _packetManager.getPacketId<ClientConnectionDto>()) {
                SPDLOG_ERROR("Invalid packet received from unauthenticated connection");
                return;
            } else {
                connection.valid = true;
            }

            auto handler = _packetManager.getHandlerByPacketId(packet.type);

            if (handler)
                handler(decompressedData, connection);

            if (packet.type == _packetManager.getPacketId<ClientDisconnectionDto>())
                return;

            toRemove.push_back(order);
        }

        for (std::int32_t order : toRemove)
            client.pendingPackets.erase(order);
    }

    bool ReliableSocket::isConnected(const Connection &connection) const {
        return this->_clients.contains(connection.endpoint) && this->_clients.at(connection.endpoint).connected;
    }

    void ReliableSocket::removeClient(const BBOC::Connection &connection) {
        this->_clients.erase(connection.endpoint);
    }

    void ReliableSocket::cleanup() {
        this->_clients.clear();
    }

    void ReliableSocket::flush() {
        this->_packetManager.flush();
    }

    void ReliableSocket::update(BBOC::Connection &connection) {
        if (!this->_clients.contains(connection.endpoint))
            return;

        MissingPacketDto dto = this->createMissingPacketDto(connection);
        this->sendPacket<MissingPacketDto>(connection, dto);
    }

    rfl::Bytestring ReliableSocket::reassemblePacket(const std::vector<std::optional<Packet>> &packets) {
        rfl::Bytestring data;
        for (const auto &packet : packets) {
            if (!packet.has_value())
                continue;

            data.insert(data.end(), packet->data.begin(), packet->data.end());
        }

        return data;
    }

    std::size_t ReliableSocket::countValidPackets(const std::vector<std::optional<Packet>> &packets) {
        std::size_t count = 0;
        for (const auto &packet : packets) {
            if (packet.has_value())
                count++;
        }

        return count;
    }

    MissingPacketDto ReliableSocket::createMissingPacketDto(const Connection &connection) {
        MissingPacketDto dto;

        if (!this->_clients.contains(connection.endpoint))
            return dto;

        ReliableClient &client = this->_clients[connection.endpoint];
        dto.lastReceivedPacket = client.lastReceivedPacket;

        for (const auto &missingPacket : client.missingPackets) {
            for (const auto &fragment : missingPacket.second) {
                PacketFragmentDto fragmentDto;
                fragmentDto.packetId = missingPacket.first;
                fragmentDto.fragmentId = fragment;
                dto.missingPackets.push_back(fragmentDto);
            }
        }

        return dto;
    }
} // BBOC
