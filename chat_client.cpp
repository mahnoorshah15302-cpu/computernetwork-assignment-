// chat_client.cpp
#include <atomic>
#include <iostream>
#include <string>
#include <thread>
#include "net.hpp"

namespace {

static void recv_loop(int sock, std::atomic<bool>& running) {
    std::string buf;
    char chunk[512];

    while (running.load()) {
        long long n = net::recv_some(sock, chunk, sizeof(chunk));
        if (n <= 0) {
            break;
        }
        buf.append(chunk, static_cast<size_t>(n));

        for (;;) {
            auto nl = buf.find('\n');
            if (nl == std::string::npos) {
                break;
            }
            std::string line = buf.substr(0, nl);
            buf.erase(0, nl + 1);
            if (!line.empty() && line.back() == '\r') {
                line.pop_back();
            }
            std::cout << line << std::endl;
        }
    }

    running.store(false);
}

} // namespace

int main(int argc, char** argv) {
    const char* host = (argc > 1) ? argv[1] : "127.0.0.1";
    const char* port = (argc > 2) ? argv[2] : "6000";

    try {
        net::Runtime runtime;
        net::Socket sock = net::tcp_connect(host, port);
        std::atomic<bool> running{true};

        std::thread reader(recv_loop, sock.get(), std::ref(running));

        std::string line;
        while (running.load() && std::getline(std::cin, line)) {
            if (!running.load()) {
                break;
            }
            std::string wire = line + "\n";
            net::send_all(sock.get(), wire.data(), wire.size());
            if (line == "/quit") {
                running.store(false);
                break;
            }
        }

        running.store(false);
        net::shutdown_send(sock.get());
        if (reader.joinable()) {
            reader.join();
        }
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << "\n";
        return 1;
    }
}
