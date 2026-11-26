#include "net.hpp"

#include <algorithm>
#include <cctype>
#include <iostream>
#include <string>
#include <vector>

constexpr int MAX_CLIENTS = 60;
constexpr size_t MAX_LINE = 1024;

struct Client {
    net::Socket socket;
    std::string name;
    std::string inbuf;
};

std::vector<Client> clients;
int next_user = 1;

void send_text(socket_t s, const std::string& text) {
    if (!net::send_all(s, text.data(), text.size())) {
        std::cerr << "Send failed.\n";
    }
}

void broadcast(const std::string& message, socket_t except = INVALID_SOCK) {
    for (auto& client : clients) {
        if (client.socket.get() != except) {
            send_text(client.socket.get(), message);
        }
    }
}

bool valid_name(const std::string& name) {
    if (name.empty() || name.size() > 16) return false;

    for (unsigned char c : name) {
        if (!std::isalnum(c) && c != '_') return false;
    }

    return true;
}

bool name_exists(const std::string& name, socket_t except) {
    for (const auto& client : clients) {
        if (client.socket.get() != except && client.name == name) {
            return true;
        }
    }

    return false;
}

void remove_client(size_t index) {
    std::string name = clients[index].name;

    clients.erase(clients.begin() + index);

    broadcast(name + " left\n");
    std::cout << name << " disconnected.\n";
}

void handle_line(size_t index, std::string line) {
    socket_t sender = clients[index].socket.get();
    std::string name = clients[index].name;

    if (!line.empty() && line.back() == '\r') {
        line.pop_back();
    }

    if (line == "/quit") {
        send_text(sender, "Goodbye!\n");
        clients[index].socket.reset();
        return;
    }

    if (line == "/who") {
        std::string response = "Users:";

        for (const auto& client : clients) {
            response += " " + client.name;
        }

        response += "\n";
        send_text(sender, response);
        return;
    }

    if (line.rfind("/nick ", 0) == 0) {
        std::string new_name = line.substr(6);

        if (!valid_name(new_name)) {
            send_text(sender, "Error: invalid name\n");
            return;
        }

        if (name_exists(new_name, sender)) {
            send_text(sender, "Error: that name is in use\n");
            return;
        }

        clients[index].name = new_name;

        broadcast(name + " is now " + new_name + "\n");
        return;
    }

    if (!line.empty() && line[0] == '/') {
        send_text(sender, "Error: unknown command\n");
        return;
    }

    if (!line.empty()) {
        broadcast(name + ": " + line + "\n", sender);
    }
}

int main(int argc, char* argv[]) {
    try {
        net::Runtime runtime;

        std::string port = (argc > 1) ? argv[1] : "6000";

        net::Socket listener = net::tcp_listen(port.c_str(), MAX_CLIENTS);

        std::cout << "Chat server listening on port "
                  << port << "...\n";

        while (true) {
            fd_set readfds;
            FD_ZERO(&readfds);

            FD_SET(listener.get(), &readfds);
            socket_t max_fd = listener.get();

            for (const auto& client : clients) {
                FD_SET(client.socket.get(), &readfds);

                if (client.socket.get() > max_fd) {
                    max_fd = client.socket.get();
                }
            }

            int ready = select(
                static_cast<int>(max_fd + 1),
                &readfds,
                nullptr,
                nullptr,
                nullptr
            );

            if (ready <= 0) continue;

            if (FD_ISSET(listener.get(), &readfds)) {
                sockaddr_in address{};
                sock_len address_len = sizeof(address);

                socket_t new_socket = accept(
                    listener.get(),
                    reinterpret_cast<sockaddr*>(&address),
                    &address_len
                );

                if (new_socket != INVALID_SOCK) {
                    if (clients.size() >= MAX_CLIENTS) {
                        send_text(new_socket, "Server is full.\n");
                        net::close_socket(new_socket);
                    } else {
                        std::string name = "user" +
                            std::to_string(next_user++);

                        clients.push_back({
                            net::Socket(new_socket),
                            name,
                            ""
                        });

                        send_text(new_socket,
                                  "Welcome! Your name is " +
                                  name + "\n");

                        broadcast(name + " joined\n", new_socket);

                        std::cout << name << " connected.\n";
                    }
                }
            }

            for (size_t i = 0; i < clients.size();) {
                socket_t s = clients[i].socket.get();

                if (!FD_ISSET(s, &readfds)) {
                    ++i;
                    continue;
                }

                char buffer[2048];

                long long received = net::recv_some(
                    s, buffer, sizeof(buffer)
                );

                if (received <= 0) {
                    remove_client(i);
                    continue;
                }

                clients[i].inbuf.append(
                    buffer, static_cast<size_t>(received)
                );

                bool disconnected = false;

                while (true) {
                    size_t pos = clients[i].inbuf.find('\n');

                    if (pos == std::string::npos) break;

                    if (pos > MAX_LINE) {
                        clients[i].socket.reset();
                        disconnected = true;
                        break;
                    }

                    std::string line =
                        clients[i].inbuf.substr(0, pos);

                    clients[i].inbuf.erase(0, pos + 1);

                    handle_line(i, line);

                    if (!clients[i].socket.valid()) {
                        disconnected = true;
                        break;
                    }
                }

                if (disconnected) {
                    remove_client(i);
                    continue;
                }

                if (clients[i].inbuf.size() > MAX_LINE) {
                    clients[i].socket.reset();
                    remove_client(i);
                    continue;
                }

                ++i;
            }
        }
    }
    catch (const std::exception& e) {
        std::cerr << "Server error: " << e.what() << '\n';
        return 1;
    }

    return 0;
}