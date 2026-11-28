// framed_poll_server.cpp
#include <arpa/inet.h>
#include <cstdint>
#include <cstring>
#include <iostream>
#include <poll.h>
#include <string>
#include <unistd.h>
#include <vector>
#include "net.hpp"

struct ClientConn {
    int fd;
    std::string recv_buf;
    std::string send_buf;
    uint32_t msg_count = 0;
};

static void queue_frame(ClientConn& c, const std::string& payload) {
    uint32_t net_len = htonl(static_cast<uint32_t>(payload.size()));
    c.send_buf.append(reinterpret_cast<const char*>(&net_len), sizeof(net_len));
    if (!payload.empty()) {
        c.send_buf.append(payload.data(), payload.size());
    }
}

static void drain_frames(ClientConn& c) {
    while (c.recv_buf.size() >= sizeof(uint32_t)) {
        uint32_t net_len = 0;
        std::memcpy(&net_len, c.recv_buf.data(), sizeof(net_len));
        uint32_t len = ntohl(net_len);
        if (len > 1024 * 1024) {
            c.send_buf.clear();
            c.recv_buf.clear();
            return;
        }
        if (c.recv_buf.size() < sizeof(uint32_t) + len) {
            break;
        }

        std::string payload = c.recv_buf.substr(sizeof(uint32_t), len);
        c.recv_buf.erase(0, sizeof(uint32_t) + len);

        ++c.msg_count;
        std::cout << "[fd " << c.fd << "] Frame #" << c.msg_count
                  << " (" << payload.size() << " bytes): [" << payload << "]\n";

        std::string reply = "ACK #" + std::to_string(c.msg_count) + " (" +
                            std::to_string(payload.size()) + "B): " + payload;
        queue_frame(c, reply);
    }
}

static short revents_for_fd(const std::vector<pollfd>& pfds, int fd) {
    for (const auto& p : pfds) {
        if (p.fd == fd) {
            return p.revents;
        }
    }
    return 0;
}

int main(int argc, char** argv) {
    const char* port = (argc > 1) ? argv[1] : "7001";
    try {
        net::Runtime runtime;
        net::Socket listener = net::tcp_listen(port);
        std::cout << "Multiplexed framed server listening on port " << port << std::endl;

        std::vector<ClientConn> clients;

        for (;;) {
            std::vector<pollfd> pfds;
            pfds.reserve(1 + clients.size());
            pfds.push_back(pollfd{listener.get(), POLLIN, 0});

            for (const auto& c : clients) {
                short events = POLLIN;
                if (!c.send_buf.empty()) {
                    events |= POLLOUT;
                }
                pfds.push_back(pollfd{c.fd, events, 0});
            }

            int ready = poll(pfds.data(), static_cast<nfds_t>(pfds.size()), -1);
            if (ready < 0) {
                if (errno == EINTR) continue;
                break;
            }

            if (pfds.at(0).revents & POLLIN) {
                sockaddr_storage peer{};
                sock_len_t peer_len = sizeof(peer);
                int cfd = accept(listener.get(),
                                 reinterpret_cast<sockaddr*>(&peer), &peer_len);
                if (cfd >= 0) {
                    std::cout << "Client connected: "
                              << net::peer_name(reinterpret_cast<sockaddr*>(&peer), peer_len)
                              << " (fd " << cfd << ")\n";
                    clients.push_back(ClientConn{cfd, "", "", 0});
                }
            }

            for (size_t i = 0; i < clients.size(); ) {
                int cfd = clients.at(i).fd;
                short rev = revents_for_fd(pfds, cfd);
                bool closed = false;

                if (rev & (POLLERR | POLLHUP | POLLNVAL)) {
                    closed = true;
                }

                if (!closed && (rev & POLLIN)) {
                    char chunk[512];
                    long long n = net::recv_some(cfd, chunk, sizeof(chunk));
                    if (n <= 0) {
                        closed = true;
                    } else {
                        clients.at(i).recv_buf.append(chunk, static_cast<size_t>(n));
                        drain_frames(clients.at(i));
                    }
                }

                if (!closed && !clients.at(i).send_buf.empty() && (rev & POLLOUT)) {
                    try {
                        net::send_all(cfd,
                                      clients.at(i).send_buf.data(),
                                      clients.at(i).send_buf.size());
                        clients.at(i).send_buf.clear();
                    } catch (...) {
                        closed = true;
                    }
                }

                if (closed) {
                    std::cout << "Client disconnected (fd " << cfd << ")\n";
                    close(cfd);
                    clients.erase(clients.begin() + static_cast<long>(i));
                } else {
                    ++i;
                }
            }
        }
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << "\n";
        return 1;
    }
}
