// thread_server.cpp
#include <atomic>
#include <iostream>
#include <mutex>
#include <string>
#include <thread>
#include <utility>
#include "net.hpp"

static std::mutex g_io_mutex;
static std::atomic<int> g_active_clients{0};

static void log_line(const std::string& msg) {
    std::lock_guard<std::mutex> lock(g_io_mutex);
    std::cout << msg << std::endl;
}

static void handle_client(net::Socket client, std::string peer) {
    int count = ++g_active_clients;
    log_line("Client connected: " + peer + " | Active clients: " + std::to_string(count));

    try {
        char buf[1024];
        for (;;) {
            long long n = net::recv_some(client.get(), buf, sizeof(buf));
            if (n <= 0) {
                break;
            }
            net::send_all(client.get(), buf, static_cast<size_t>(n));
        }
    } catch (const std::exception& e) {
        log_line("Client error (" + peer + "): " + e.what());
    }

    int remaining = --g_active_clients;
    log_line("Client disconnected: " + peer + " | Active clients: " + std::to_string(remaining));
}

int main(int argc, char** argv) {
    const char* port = (argc > 1) ? argv[1] : "5001";
    try {
        net::Runtime runtime;
        net::Socket listener = net::tcp_listen(port);
        log_line(std::string("Thread server listening on port ") + port);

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
        log_line(std::string("Error: ") + e.what());
        return 1;
    }
}
