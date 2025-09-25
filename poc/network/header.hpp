#pragma once

#include <string>
#include <utility>
#include <vector>
#include <cstdint>
#include <iostream>
#include <asio.hpp>
#include <set>
#include <cstdlib>
#include <regex>

#include <rfl.hpp>
#include <rfl/flexbuf.hpp>

//struct Packet {
//    std::uint32_t type;
//    std::uint32_t order;
//    std::uint32_t checksum;
//    std::vector<char> data;
//};

struct DataPacket {
    std::string data;
};

struct AnotherDataPacket {
    std::string data;
    int number;
};

//std::uint32_t compute_checksum(const std::vector<char>& data) {
//    int checksum = 0;
//    for (char c : data) {
//        checksum += static_cast<int>(c);
//    }
//    return checksum;
//}
//
//bool validate_checksum(const std::vector<char>& data, std::uint32_t checksum) {
//    return compute_checksum(data) == checksum;
//}
//
//template <typename T>
//std::vector<char> send_packet(
//        asio::ip::udp::socket& socket,
//        const asio::ip::udp::endpoint& server_endpoint,
//        const T packet
//) {
//    static std::uint32_t c = 0;
//    auto bytes = rfl::flexbuf::write(packet);
//    auto p = Packet{0, c++, compute_checksum(bytes), bytes};
//    std::cout << "[INFO] Sending packet to server." << std::endl;
//    bytes = rfl::flexbuf::write(p);
//
//    socket.send_to(asio::buffer(bytes), server_endpoint);
//    return bytes;
//}
//
//template <typename T>
//using ListenerCallback = void (*)(T packet);
//
//template <typename T>
//void registerListener(ListenerCallback<T> callback) {
//    static std::map<std::string, void *> callbacks;
//
//    callbacks.emplace(typeid(T).name(), callback);
//}
//
//template <typename T>
//using DeserializationCallback = T (*)(std::vector<char>);
//
//template <typename T>
//void registerPacket() {
//    static std::map<std::string, DeserializationCallback<T>> ids;
//
//    ids.emplace(typeid(T).name(), rfl::flexbuf::read<T>);
//}
//
//DataPacket receive_packet(
//        asio::ip::udp::socket& socket,
//        asio::ip::udp::endpoint& client_endpoint
//) {
//    std::vector<char> recvBuffer(1024);
//    size_t len = socket.receive_from(asio::buffer(recvBuffer), client_endpoint);
//    const auto trimmedBuffer = std::vector<char>(recvBuffer.begin(), recvBuffer.begin() + len);
//
//    std::cout << "[INFO] Response received from server." << std::endl;
//    std::cout << "[DEBUG] Raw response data: ";
//    for (size_t i = 0; i < len; ++i) {
//        std::cout << std::hex << static_cast<int>(recvBuffer[i]) << " ";
//    }
//    std::cout << std::endl;
//
//    const auto packetResult = rfl::flexbuf::read<Packet>(trimmedBuffer);
//    if (!packetResult) {
//        std::cerr << "[ERROR] Failed to deserialize received packet." << std::endl;
//        return DataPacket{};
//    }
//    std::cout << "[INFO] Packet validated successfully. [TYPE: " << packetResult.value().type
//              << "] ORDER: " << packetResult.value().order << std::endl;
//
//    const auto& packet = packetResult.value();
//    if (!validate_checksum(packet.data, packet.checksum)) {
//        std::cerr << "[ERROR] Invalid checksum in received packet." << std::endl;
//        return DataPacket{};
//    }
//
//    const auto dataPacketResult = rfl::flexbuf::read<DataPacket>(packet.data);
//    return dataPacketResult.value();
//}
