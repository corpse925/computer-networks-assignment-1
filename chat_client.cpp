#include "net.hpp"

#include <atomic>
#include <iostream>
#include <string>
#include <thread>

std::atomic<bool> running{true};

void receive_messages(socket_t server) {
    char buffer[2048];

    while (running) {
        long long received =
            net::recv_some(server, buffer, sizeof(buffer));

        if (received <= 0) {
            running = false;
            std::cout << "\nDisconnected from server.\n";
            break;
        }

        std::cout.write(buffer, received);
        std::cout.flush();
    }
}

int main(int argc, char* argv[]) {
    try {
        net::Runtime runtime;

        if (argc < 3) {
            std::cerr << "Usage: " << argv[0]
                      << " <server_ip> <port>\n";
            return 1;
        }

        net::Socket server =
            net::tcp_connect(argv[1], argv[2]);

        std::cout << "Connected to chat server.\n";
        std::cout << "Commands: /nick NAME, /who, /quit\n";

        std::thread receiver(
            receive_messages, server.get()
        );

        std::string line;

        while (running && std::getline(std::cin, line)) {
            line += '\n';

            if (!net::send_all(
                    server.get(), line.data(), line.size())) {
                std::cout << "Send failed.\n";
                break;
            }

            if (line == "/quit\n") {
                break;
            }
        }

        running = false;
        server.reset();

        if (receiver.joinable()) {
            receiver.join();
        }
    }
    catch (const std::exception& e) {
        std::cerr << "Client error: " << e.what() << '\n';
        return 1;
    }

    return 0;
}