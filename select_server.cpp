// select_server.cpp - Tutorial 9: TCP echo server using select()
#include <iostream>
#include <vector>
#include <algorithm>
#include "net.hpp"

int main(int argc, char** argv) {
    const char* port = (argc > 1) ? argv[1] : "5000";

    try {
        net::Runtime runtime;
        net::Socket listener = net::tcp_listen(port);

        std::vector<net::Socket> clients;

        std::cout << "Select server listening on port " << port << "\n";

        for (;;) {
            fd_set readfds;
            FD_ZERO(&readfds);

            FD_SET(listener.get(), &readfds);
            socket_t max_fd = listener.get();

            for (const auto& client : clients) {
                FD_SET(client.get(), &readfds);
                if (client.get() > max_fd)
                    max_fd = client.get();
            }

            int activity = select(
                static_cast<int>(max_fd) + 1,
                &readfds, nullptr, nullptr, nullptr
            );

            if (activity < 0)
                continue;

            // Check for a new client
            if (FD_ISSET(listener.get(), &readfds)) {
                net::Socket client(accept(listener.get(), nullptr, nullptr));

                if (client.valid()) {
                    std::cout << "New client connected\n";
                    clients.push_back(std::move(client));
                }
            }

            // Check existing clients
            for (auto it = clients.begin(); it != clients.end();) {
                if (!FD_ISSET(it->get(), &readfds)) {
                    ++it;
                    continue;
                }

                char buffer[1024];
                long long n = net::recv_some(
                    it->get(), buffer, sizeof(buffer)
                );

                if (n <= 0) {
                    std::cout << "Client disconnected\n";
                    it = clients.erase(it);
                    continue;
                }

                // Echo received data back to the same client
                if (!net::send_all(
                    it->get(), buffer, static_cast<size_t>(n)
                )) {
                    it = clients.erase(it);
                    continue;
                }

                ++it;
            }
        }
    }
    catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << "\n";
        return 1;
    }
}
