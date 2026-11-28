// echo_server.cpp
#include <iostream>
#include <string>
#include "net.hpp"

int main(int argc, char** argv) {
    const char* port = (argc > 1) ? argv[1] : "5000";
    try {
        net::Runtime runtime;
        net::Socket listener = net::tcp_listen(port);
        std::cout << "Echo server listening on port " << port << std::endl;

        for (;;) {
            sockaddr_storage peer{};
            sock_len_t peer_len = sizeof(peer);
            net::Socket client(accept(listener.get(),
                                      reinterpret_cast<sockaddr*>(&peer), &peer_len));
            if (!client.valid()) continue;

            std::cout << "Client connected: "
                      << net::peer_name(reinterpret_cast<sockaddr*>(&peer), peer_len)
                      << std::endl;

            std::string buffer;
            char chunk[512];
            for (;;) {
                long long n = net::recv_some(client.get(), chunk, sizeof(chunk));
                if (n <= 0) break;
                buffer.append(chunk, static_cast<size_t>(n));

                size_t pos;
                while ((pos = buffer.find('\n')) != std::string::npos) {
                    std::string line = buffer.substr(0, pos + 1);
                    buffer.erase(0, pos + 1);
                    net::send_all(client.get(), line.data(), line.size());
                }
            }

            std::cout << "Client disconnected" << std::endl;
        }
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << "\n";
        return 1;
    }
}
