#include "bboc/engine/subsystem/network/PacketManager.hpp"

namespace BBOC {
    void PacketManager::sendRawPacket(asio::ip::udp::socket &socket, const asio::ip::udp::endpoint& endpoint,
                       const std::vector<Packet> &packets) {
        for (const auto &packet : packets)
            sendFragmentedPacket(socket, endpoint, packet);
    }

    void PacketManager::sendFragmentedPacket(asio::ip::udp::socket &socket, const asio::ip::udp::endpoint& endpoint,
                              const Packet &packet) {
        std::lock_guard<std::mutex> lock(_packetQueueMutex);

        auto data = rfl::bson::to_buffer(packet);
        _packetQueue.emplace_back(this->bufferToBytestring(data));
        ::bson_free(data.first);

        auto packetDataIt = --_packetQueue.cend();
        socket.async_send_to(asio::buffer(*packetDataIt), endpoint,
             [](std::error_code ec, [[maybe_unused]] std::size_t size) {
                 if (!ec)
                     return;

                 SPDLOG_ERROR("Error sending to server: {}", ec.message());
             }
        );
    }

    void PacketManager::flush() {
        std::lock_guard<std::mutex> lock(_packetQueueMutex);

        PacketQueue queue;
        _packetQueue.swap(queue);
    }

    Handler PacketManager::getHandlerByPacketId(std::uint32_t id) {
        if (_ids.find(id) == _ids.end())
            throw InvalidPacketException(std::format("Packet with id {} not registered", id).c_str());
        return _handlers[_ids[id]];
    }

    void PacketManager::setPacketIndex(int index) {
        _index = index;
    }

    std::uint32_t PacketManager::computeChecksum(const rfl::Bytestring &data) {
        int checksum = 0;
        for (std::size_t i = 0; i < data.size(); i++) {
            checksum += static_cast<int>(data[i]);
        }
        return checksum;
    }

    bool PacketManager::validateChecksum(const rfl::Bytestring &data, std::uint32_t checksum) {
        return computeChecksum(data) == checksum;
    }

    rfl::Bytestring PacketManager::bufferToBytestring(const std::pair<uint8_t *, std::size_t> &data) {
        return {reinterpret_cast<const std::byte*>(data.first), data.second};
    }

    rfl::Bytestring PacketManager::compressData(const std::pair<const std::uint8_t *, std::size_t> &input) {
        std::ostringstream compressedStream;
        zstr::ostream zstream(compressedStream);

        zstream.write(reinterpret_cast<const char *>(input.first), input.second);
        zstream.flush();

        std::string compressedString = compressedStream.str();

        return {reinterpret_cast<const std::byte*>(compressedString.data()), compressedString.size()};
    }

    rfl::Bytestring PacketManager::decompressData(const rfl::Bytestring &compressedData) {
        std::string compressedString(reinterpret_cast<const char *>(compressedData.data()), compressedData.size());
        std::istringstream compressedStream(compressedString);
        zstr::istream zstream(compressedStream);

        std::ostringstream decompressedStream;
        decompressedStream << zstream.rdbuf();

        std::string decompressedString = decompressedStream.str();

        return {reinterpret_cast<const std::byte*>(decompressedString.data()), decompressedString.size()};
    }

    std::vector<rfl::Bytestring> PacketManager::splitPacket(const rfl::Bytestring &data) {
        std::vector<rfl::Bytestring> packets;
        std::size_t packetSize = 1400;
        std::size_t numPackets = data.size() / packetSize + 1;
        for (std::size_t i = 0; i < numPackets; i++) {
            std::size_t maxSize = std::min(packetSize, data.size() - i * packetSize);
            packets.emplace_back(data.begin() + i * packetSize, data.begin() + (i + 1) * maxSize);
        }
        return packets;
    }
}
