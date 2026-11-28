// framed_client.cpp
#include <arpa/inet.h>
#include <cstdint>
#include <iostream>
#include <string>
#include <vector>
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
    const char* host = (argc > 1) ? argv[1] : "127.0.0.1";
    const char* port = (argc > 2) ? argv[2] : "7000";
    try {
        net::Runtime runtime;
        net::Socket s = net::tcp_connect(host, port);

        // Send 3 frames back-to-back, including embedded newlines & empty frame
        std::vector<std::string> frames = {
            "First message",
            "Line one\nLine two\nLine three",
            ""
        };

        for (const auto& f : frames) {
            send_frame(s.get(), f);
        }

        for (size_t i = 0; i < frames.size(); ++i) {
            std::string reply;
            if (!recv_frame(s.get(), reply)) {
                std::cerr << "Connection closed early\n";
                return 1;
            }
            std::cout << "Received -> [" << reply << "]\n";
        }
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << "\n";
        return 1;
    }
}
