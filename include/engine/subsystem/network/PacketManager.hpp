#pragma once

#include <rfl/bson.hpp>
#include <spdlog/spdlog.h>
#include <asio.hpp>
#include <zstr.hpp>

#include <vector>
#include <deque>
#include <functional>
#include <unordered_map>
#include <string>
#include <mutex>
#include <iostream>

#include "bboc/engine/subsystem/network/exception/InvalidPacketException.hpp"
#include "bboc/engine/subsystem/network/Packet.hpp"
#include "bboc/engine/subsystem/network/Connection.hpp"

#include "bson/bson.h"

#include "bboc/engine/subsystem/network/dto/client/ClientConnectionDto.hpp"

namespace BBOC {
    using Handler = std::function<void (rfl::Bytestring &, Connection &connection)>;

    class PacketManager {
    public:
        template<typename T, typename U>
        using TMethod = void (U::*)(const T *, Connection &connection);

        template<class T>
        using TListener = std::function<void(const T *, Connection &connection)>;
        using Listener = std::function<void(const void *, Connection &connection)>;

		using PacketQueue = std::deque<rfl::Bytestring>;

        template<class T>
        void registerPacket() {
            std::size_t typeHash = typeid(T).hash_code();
            if (_handlers.find(typeHash) != _handlers.end())
                return;

            _ids.emplace(_index++, typeHash);
            _handlers[typeHash] = [this](rfl::Bytestring data, Connection &connection) {
                rfl::Result<T> packet = rfl::bson::read<T>(reinterpret_cast<const char *>(data.data()), data.size());
                if (!packet)
                    return;

                handlePacketEvent(packet.value(), connection);
            };
        }

        template<class T>
        void sendPacket(asio::ip::udp::socket &socket, asio::ip::udp::endpoint endpoint, T &packet) {
            std::vector<Packet> data = serializePacket(packet);
            sendRawPacket(socket, endpoint, data);
        }

        template<class T>
        std::vector<Packet> serializePacket(const T &packet) {
            auto data = rfl::bson::to_buffer(packet);
            rfl::Bytestring bytes = compressData(data);
            ::bson_free(data.first);

            std::vector<rfl::Bytestring> reliablePackets = splitPacket(bytes);
            std::uint8_t count = reliablePackets.size();

            std::vector<Packet> packets;

            for (std::uint8_t i = 0; i < count; i++) {
                rfl::Bytestring &reliablePacket = reliablePackets[i];
                Packet pck{
                    getPacketId<T>(),
                    isSafePacket<T>() ? _safePacketOrderCount++ : _unsafePacketOrderCount--,
                    i, count,
                    computeChecksum(reliablePacket),
                    reliablePacket
                };

                packets.push_back(pck);
            }

            return packets;
        }

        void sendRawPacket(asio::ip::udp::socket &socket, const asio::ip::udp::endpoint& endpoint,
                           const std::vector<Packet> &packets);
        void sendFragmentedPacket(asio::ip::udp::socket &socket, const asio::ip::udp::endpoint& endpoint,
                                  const Packet &packet);

		void flush();

        template<typename T>
        void registerListener(TListener<T> listener) {
            const std::size_t id = typeid(T).hash_code();
            if (_handlers.find(id) == _handlers.end()) {
                _listeners.emplace(id, std::vector<Listener>());
            }

            _listeners[id].push_back([listener = std::move(listener)](const void *packet, Connection &connection) {
                listener(static_cast<const T *>(packet), connection);
            });
        }

        template<typename T, typename U>
        void registerListener(U *self, TMethod<T, U> method) {
            registerListener<T>([self, method](const T *packet, Connection &connection) {
                (self->*method)(packet, connection);
            });
        }

        template<typename T>
        void handlePacketEvent(T &packet, Connection &connection) {
            const std::size_t id = typeid(T).hash_code();
            auto it = _listeners.find(id);

            if (it == _listeners.end())
                return;

            for (const Listener &listener : it->second) {
                T *p = &packet;
                listener(static_cast<const void *>(p), connection);
            }
        }

        Handler getHandlerByPacketId(std::uint32_t id);
        void setPacketIndex(int index);

        template<class T>
        std::uint32_t getPacketId() {
            std::size_t typeHash = typeid(T).hash_code();

            for (const auto& [id, hash] : _ids) {
                if (hash == typeHash)
                    return id;
            }
            throw InvalidPacketException("Packet not registered");
        }

        rfl::Bytestring compressData(const std::pair<const std::uint8_t *, std::size_t> &input);
        rfl::Bytestring decompressData(const rfl::Bytestring &compressedData);

        template<class T>
        void registerSafePacket() {
            _safePacketIds.insert(getPacketId<T>());
        }

        template<class T>
        bool isSafePacket() {
            return _safePacketIds.contains(getPacketId<T>());
        }

        bool isSafePacket(std::uint32_t id) {
            return _safePacketIds.contains(id);
        }

    private:
        std::uint32_t computeChecksum(const rfl::Bytestring &data);
        bool validateChecksum(const rfl::Bytestring &data, std::uint32_t checksum);
        rfl::Bytestring bufferToBytestring(const std::pair<uint8_t *, std::size_t> &data);

        std::vector<rfl::Bytestring> splitPacket(const rfl::Bytestring &data);

        std::unordered_map<std::size_t, Handler> _handlers;
        std::map<std::size_t, std::vector<Listener>> _listeners;
        std::map<std::size_t, std::size_t> _ids;
        std::set<std::uint32_t> _safePacketIds;

        std::mutex _packetQueueMutex;
		PacketQueue _packetQueue;

        std::int32_t _safePacketOrderCount = 0;
        std::int32_t _unsafePacketOrderCount = 0;
        std::size_t _index = 0;
    };
}
