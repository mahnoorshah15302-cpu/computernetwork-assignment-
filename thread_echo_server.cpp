// thread_echo_server.cpp
#include <iostream>
#include <string>
#include <thread>
#include <utility>
#include "net.hpp"

static void handle_client(net::Socket client, std::string peer) {
    try {
        std::cout << "Client connected: " << peer << std::endl;

        char buf[1024];
        for (;;) {
            long long n = net::recv_some(client.get(), buf, sizeof(buf));
            if (n <= 0) {
                break;
            }
            net::send_all(client.get(), buf, static_cast<size_t>(n));
        }

        std::cout << "Client disconnected: " << peer << std::endl;
    } catch (const std::exception& e) {
        std::cerr << "Client error (" << peer << "): " << e.what() << "\n";
    }
}

int main(int argc, char** argv) {
    const char* port = (argc > 1) ? argv[1] : "5001";
    try {
        net::Runtime runtime;
        net::Socket listener = net::tcp_listen(port);
        std::cout << "Thread-per-client echo server listening on port " << port << std::endl;

        for (;;) {
            sockaddr_storage addr{};
            sock_len_t addr_len = sizeof(addr);
            net::Socket client(accept(listener.get(),
                                      reinterpret_cast<sockaddr*>(&addr), &addr_len));
            if (!client.valid()) {
                continue;
            }

            std::string peer = net::peer_name(reinterpret_cast<sockaddr*>(&addr), addr_len);
            std::thread(handle_client, std::move(client), std::move(peer)).detach();
        }
    } catch (const std::exception& e) {
        std::cerr << "Server error: " << e.what() << "\n";
        return 1;
    }
}
