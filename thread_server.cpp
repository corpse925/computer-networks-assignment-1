// thread_server.cpp - multi-client threaded echo server
#include <iostream>
#include <atomic>
#include <mutex>
#include <thread>
#include "net.hpp"

std::atomic<int> active_clients{0};
std::mutex log_mutex;

void handle_client(net::Socket client, std::string who) {
    ++active_clients;

    {
        std::lock_guard<std::mutex> lock(log_mutex);
        std::cout << who << " connected. Active clients: "
                  << active_clients.load() << std::endl;
    }

    char buffer[1024];

    for (;;) {
        long long n = net::recv_some(client.get(), buffer, sizeof buffer);

        if (n <= 0) {
            break;
        }

        if (!net::send_all(client.get(), buffer, static_cast<size_t>(n))) {
            break;
        }
    }

    --active_clients;

    {
        std::lock_guard<std::mutex> lock(log_mutex);
        std::cout << who << " disconnected. Active clients: "
                  << active_clients.load() << std::endl;
    }
}

int main(int argc, char** argv) {
    const char* port = (argc > 1) ? argv[1] : "5000";

    try {
        net::Runtime runtime;
        net::Socket listener = net::tcp_listen(port);

        std::cout << "Thread server listening on port "
                  << port << std::endl;

        for (;;) {
            sockaddr_storage peer{};
            sock_len peer_len = sizeof peer;

            net::Socket client(
                accept(listener.get(),
                       reinterpret_cast<sockaddr*>(&peer),
                       &peer_len)
            );

            if (!client.valid()) {
                std::cerr << "Accept failed\n";
                continue;
            }

            std::string who =
                net::peer_name(reinterpret_cast<sockaddr*>(&peer), peer_len);

            std::thread(handle_client, std::move(client), who).detach();
        }

    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << "\n";
        return 1;
    }
}
