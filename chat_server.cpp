// chat_server.cpp
#include <algorithm>
#include <cctype>
#include <cerrno>
#include <cstddef>
#include <iostream>
#include <string>
#include <sys/select.h>
#include <unistd.h>
#include <vector>
#include "net.hpp"

namespace {

constexpr size_t kMaxClients = 60;
constexpr size_t kMaxLineBytes = 1024;

struct Client {
    int fd;
    std::string name;
    std::string inbuf;
};

static bool send_line(int fd, const std::string& line) {
    std::string out = line;
    if (out.empty() || out.back() != '\n') {
        out.push_back('\n');
    }
    try {
        net::send_all(fd, out.data(), out.size());
        return true;
    } catch (...) {
        return false;
    }
}

static void broadcast(const std::vector<Client>& clients,
                      const std::string& line,
                      int exclude_fd = -1) {
    for (const auto& c : clients) {
        if (c.fd != exclude_fd) {
            send_line(c.fd, line);
        }
    }
}

static bool valid_nick(const std::string& name) {
    if (name.size() < 1 || name.size() > 16) {
        return false;
    }
    for (unsigned char ch : name) {
        if (!std::isalnum(ch) && ch != '_') {
            return false;
        }
    }
    return true;
}

static bool nick_in_use(const std::vector<Client>& clients,
                        const std::string& name,
                        size_t self_idx) {
    for (size_t i = 0; i < clients.size(); ++i) {
        if (i != self_idx && clients[i].name == name) {
            return true;
        }
    }
    return false;
}

static void trim_spaces_and_cr(std::string& s) {
    while (!s.empty() && (s.front() == ' ' || s.front() == '\t')) {
        s.erase(s.begin());
    }
    while (!s.empty() && (s.back() == ' ' || s.back() == '\t' || s.back() == '\r')) {
        s.pop_back();
    }
}

// Returns false if the client requested /quit and should be disconnected.
static bool handle_line(std::vector<Client>& clients,
                        size_t idx,
                        std::string line) {
    if (!line.empty() && line.back() == '\r') {
        line.pop_back();
    }

    int fd = clients[idx].fd;

    if (line == "/quit") {
        return false;
    }

    if (line == "/who") {
        std::string msg = "Users:";
        for (const auto& c : clients) {
            msg += " " + c.name;
        }
        send_line(fd, msg);
        return true;
    }

    if (line == "/nick" || line.rfind("/nick ", 0) == 0) {
        std::string new_name = (line.size() > 6) ? line.substr(6) : "";
        trim_spaces_and_cr(new_name);

        if (!valid_nick(new_name)) {
            send_line(fd, "Error: invalid name (use 1-16 letters, digits, or _)");
            return true;
        }
        if (nick_in_use(clients, new_name, idx)) {
            send_line(fd, "Error: that name is in use");
            return true;
        }
        std::string old_name = clients[idx].name;
        clients[idx].name = new_name;
        broadcast(clients, old_name + " is now " + new_name);
        return true;
    }

    if (!line.empty() && line[0] == '/') {
        send_line(fd, "Error: unknown command");
        return true;
    }

    broadcast(clients, clients[idx].name + ": " + line, fd);
    return true;
}

static void remove_client(std::vector<Client>& clients, size_t idx) {
    int fd = clients[idx].fd;
    std::string left_name = clients[idx].name;
    close(fd);
    clients.erase(clients.begin() + static_cast<std::ptrdiff_t>(idx));
    broadcast(clients, left_name + " left");
}

} // namespace

int main(int argc, char** argv) {
    const char* port = (argc > 1) ? argv[1] : "6000";

    try {
        net::Runtime runtime;
        net::Socket listener = net::tcp_listen(port);
        std::cout << "Chat server listening on port " << port << std::endl;

        std::vector<Client> clients;
        int next_user_num = 1;

        for (;;) {
            fd_set readfds;
            FD_ZERO(&readfds);

            int listen_fd = listener.get();
            FD_SET(listen_fd, &readfds);
            int max_fd = listen_fd;

            for (const auto& c : clients) {
                FD_SET(c.fd, &readfds);
                if (c.fd > max_fd) {
                    max_fd = c.fd;
                }
            }

            int ready = select(max_fd + 1, &readfds, nullptr, nullptr, nullptr);
            if (ready < 0) {
                if (errno == EINTR) continue;
                break;
            }

            if (FD_ISSET(listen_fd, &readfds)) {
                sockaddr_storage addr{};
                sock_len_t addr_len = sizeof(addr);
                int cfd = accept(listen_fd,
                                 reinterpret_cast<sockaddr*>(&addr), &addr_len);
                if (cfd >= 0) {
                    if (clients.size() >= kMaxClients) {
                        send_line(cfd, "Error: server is full (max 60 clients)");
                        close(cfd);
                    } else {
                        std::string uname = "user" + std::to_string(next_user_num++);
                        clients.push_back(Client{cfd, uname, ""});
                        send_line(cfd, "Welcome " + uname);
                        broadcast(clients, uname + " joined", cfd);
                    }
                }
            }

            for (size_t i = 0; i < clients.size(); ) {
                int cfd = clients[i].fd;
                if (!FD_ISSET(cfd, &readfds)) {
                    ++i;
                    continue;
                }

                char buf[512];
                long long n = net::recv_some(cfd, buf, sizeof(buf));
                if (n <= 0) {
                    remove_client(clients, i);
                    continue;
                }

                clients[i].inbuf.append(buf, static_cast<size_t>(n));

                bool keep = true;
                for (;;) {
                    auto nl = clients[i].inbuf.find('\n');
                    if (nl == std::string::npos) {
                        if (clients[i].inbuf.size() > kMaxLineBytes) {
                            send_line(cfd, "Error: line too long (max 1024 bytes)");
                            clients[i].inbuf.clear();
                        }
                        break;
                    }

                    std::string line = clients[i].inbuf.substr(0, nl);
                    clients[i].inbuf.erase(0, nl + 1);

                    if (line.size() > kMaxLineBytes) {
                        send_line(cfd, "Error: line too long (max 1024 bytes)");
                        continue;
                    }

                    if (!handle_line(clients, i, line)) {
                        keep = false;
                        break;
                    }
                }

                if (!keep) {
                    remove_client(clients, i);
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
