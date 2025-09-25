#include "header.hpp"
#include "bboc/engine/subsystem/network/PacketManager.hpp"
#include "bboc/engine/subsystem/network/Server.hpp"

using asio::ip::udp;

static BBOC::Server *server = nullptr;

void fetchDataPacket(const DataPacket *packet, BBOC::Connection &connection) {
    std::cout << "[INFO] Received packet from client at "
              << connection.endpoint.address() << ":" << connection.endpoint.port() << std::endl;
    std::cout << "[INFO] Packet data: " << packet->data << std::endl;

    // Create ACK Packet
    DataPacket ack_packet = DataPacket{"ACK"};

    // Send ACK only to the sender
    server->sendTo<DataPacket>(ack_packet, connection);
    std::cout << "[INFO] ACK packet sent to client at "
              << connection.endpoint.address() << ":" << connection.endpoint.port() << std::endl;
}

int main(int argc, char* argv[]) {
    try {
        // Check and parse command-line arguments
        if (argc != 2) {
            std::cerr << "[ERROR] Usage: " << argv[0] << " <port>" << std::endl;
            return 1;
        }

        std::string port_arg = argv[1];
        std::regex port_regex("^[0-9]{1,5}$");
        if (!std::regex_match(port_arg, port_regex)) {
            std::cerr << "[ERROR] Invalid port. Must be a number between 1 and 65535." << std::endl;
            return 1;
        }

        int port = std::stoi(port_arg);
        if (port < 1 || port > 65535) {
            std::cerr << "[ERROR] Invalid port. Must be in the range 1–65535." << std::endl;
            return 1;
        }

//        BBOC::Server serverInstance = BBOC::Server(port);
//        server = &serverInstance;

//        serverInstance.registerListener<DataPacket>(fetchInputPressedPacket);

        std::cout << "[INFO] Server initialized. Listening on port " << port << "." << std::endl;

//        serverInstance.run();
//        serverInstance.close();
        std::cout << "[INFO] Server socket closed." << std::endl;

    } catch (std::exception& e) {
        std::cerr << "[ERROR] Exception: " << e.what() << std::endl;
        return 1;
    }

    return 0;
}
