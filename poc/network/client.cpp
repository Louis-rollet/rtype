#include "header.hpp"
#include "bboc/engine/subsystem/network/PacketManager.hpp"
#include "bboc/engine/subsystem/network/Client.hpp"

using asio::ip::udp;

static bool received_ack = false;

void fetchDataPacket(const DataPacket *packet, [[maybe_unused]] BBOC::Connection &connection) {
    std::cout << "[INFO] Received data packet: " << packet->data << std::endl;
    received_ack = true;
}

int main(int argc, char* argv[]) {
    try {
        // Check and parse command-line arguments
        if (argc != 3) {
            std::cerr << "[ERROR] Usage: " << argv[0] << " <server_ip> <server_port>" << std::endl;
            return 1;
        }

        std::string server_ip = argv[1];
        std::string server_port = argv[2];

        // Validate IP address using regex
        std::regex ip_regex(
            R"((\d{1,3}\.){3}\d{1,3})"
        );
        if (!std::regex_match(server_ip, ip_regex)) {
            std::cerr << "[ERROR] Invalid IP address format." << std::endl;
            return 1;
        }

        // Validate port
        std::regex port_regex("^[0-9]{1,5}$");
        if (!std::regex_match(server_port, port_regex)) {
            std::cerr << "[ERROR] Invalid port. Must be a number between 1 and 65535." << std::endl;
            return 1;
        }

        int port = std::stoi(server_port);
        if (port < 1 || port > 65535) {
            std::cerr << "[ERROR] Invalid port. Must be in the range 1–65535." << std::endl;
            return 1;
        }

//        BBOC::Client client(server_ip, port);
//
//        client.registerListener<DataPacket>(fetchInputPressedPacket);

        std::cout << "[INFO] Client initialized. Connecting to server at " 
                  << server_ip << ":" << server_port << "." << std::endl;

        while (true) {
            std::cout << "Enter message (type 'exit' to quit): ";
            std::string user_input;
            std::getline(std::cin, user_input);

            if (user_input == "exit") {
                std::cout << "[INFO] Exiting client." << std::endl;
                break;
            }

            // Creating packet
            auto packet = DataPacket{user_input};

            received_ack = false;
//            client.sendToServer(packet);
//            client.run();
        }

//        client.close();
        std::cout << "[INFO] Socket closed." << std::endl;

    } catch (std::exception& e) {
        std::cerr << "[ERROR] Exception: " << e.what() << std::endl;
    }

    return 0;
}
