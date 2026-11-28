// echo_client.cpp
#include <iostream>
#include <string>
#include "net.hpp"

int main(int argc, char** argv) {
    const char* host = (argc > 1) ? argv[1] : "127.0.0.1";
    const char* port = (argc > 2) ? argv[2] : "5000";
    try {
        net::Runtime runtime;
        net::Socket s = net::tcp_connect(host, port);
        std::cout << "Connected to " << host << ":" << port
                  << ". Type a line and press Enter (Ctrl+D to quit).\n";

        std::string line;
        while (std::getline(std::cin, line)) {
            line.push_back('\n');
            net::send_all(s.get(), line.data(), line.size());

            std::string reply;
            char ch;
            while (reply.empty() || reply.back() != '\n') {
                long long n = net::recv_some(s.get(), &ch, 1);
                if (n <= 0) {
                    std::cout << "Server closed connection.\n";
                    return 0;
                }
                reply.push_back(ch);
            }
            std::cout << "Echo: " << reply;
        }
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << "\n";
        return 1;
    }
}
