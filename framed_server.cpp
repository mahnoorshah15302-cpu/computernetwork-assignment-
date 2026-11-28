// framed_server.cpp
#include <arpa/inet.h>
#include <cstdint>
#include <cstring>
#include <iostream>
#include <string>
#include "net.hpp"

static bool recv_exact(int sock, void* buf, size_t len) {
    char* p = static_cast<char*>(buf);
    size_t got = 0;
    while (got < len) {
        long long n = net::recv_some(sock, p + got, len - got);
        if (n <= 0) return false;
        got += static_cast<size_t>(n);
    }
    return true;
}

static bool recv_frame(int sock, std::string& out) {
    uint32_t net_len = 0;
    if (!recv_exact(sock, &net_len, sizeof(net_len))) return false;
    uint32_t len = ntohl(net_len);
    if (len > 1024 * 1024) return false; // 1 MB safety cap

    out.resize(len);
    if (len == 0) return true;
    return recv_exact(sock, &out[0], len);
}

static void send_frame(int sock, const std::string& payload) {
    uint32_t net_len = htonl(static_cast<uint32_t>(payload.size()));
    net::send_all(sock, reinterpret_cast<const char*>(&net_len), sizeof(net_len));
    if (!payload.empty()) {
        net::send_all(sock, payload.data(), payload.size());
    }
}

int main(int argc, char** argv) {
    const char* port = (argc > 1) ? argv[1] : "7000";
    try {
        net::Runtime runtime;
        net::Socket listener = net::tcp_listen(port);
        std::cout << "Framed server listening on port " << port << std::endl;

        for (;;) {
            sockaddr_storage peer{};
            sock_len_t peer_len = sizeof(peer);
            net::Socket client(accept(listener.get(),
                                      reinterpret_cast<sockaddr*>(&peer), &peer_len));
            if (!client.valid()) continue;

            std::cout << "Client connected: "
                      << net::peer_name(reinterpret_cast<sockaddr*>(&peer), peer_len)
                      << std::endl;

            std::string msg;
            int count = 0;
            while (recv_frame(client.get(), msg)) {
                ++count;
                std::cout << "Frame #" << count << " (" << msg.size() << " bytes): ["
                          << msg << "]" << std::endl;
                std::string reply = "ACK #" + std::to_string(count) + " (" +
                                    std::to_string(msg.size()) + "B): " + msg;
                send_frame(client.get(), reply);
            }

            std::cout << "Client disconnected" << std::endl;
        }
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << "\n";
        return 1;
    }
}
