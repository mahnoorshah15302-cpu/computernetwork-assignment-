// web_server.cpp
#include <filesystem>
#include <fstream>
#include <iostream>
#include <mutex>
#include <sstream>
#include <string>
#include <thread>
#include <utility>
#include "net.hpp"

namespace fs = std::filesystem;

static std::mutex g_log_mutex;

static std::string mime_type(const fs::path& p) {
    std::string ext = p.extension().string();
    if (ext == ".html" || ext == ".htm") return "text/html; charset=utf-8";
    if (ext == ".css")  return "text/css; charset=utf-8";
    if (ext == ".js")   return "application/javascript; charset=utf-8";
    if (ext == ".png")  return "image/png";
    if (ext == ".jpg" || ext == ".jpeg") return "image/jpeg";
    if (ext == ".txt")  return "text/plain; charset=utf-8";
    return "application/octet-stream";
}

static void send_response(int sock, int code, const std::string& status,
                          const std::string& content_type, const std::string& body) {
    std::ostringstream oss;
    oss << "HTTP/1.1 " << code << " " << status << "\r\n"
        << "Content-Type: " << content_type << "\r\n"
        << "Content-Length: " << body.size() << "\r\n"
        << "Connection: close\r\n\r\n";
    std::string head = oss.str();
    net::send_all(sock, head.data(), head.size());
    if (!body.empty()) {
        net::send_all(sock, body.data(), body.size());
    }
}

static bool read_file(const fs::path& p, std::string& out) {
    std::ifstream ifs(p, std::ios::binary);
    if (!ifs) return false;
    std::ostringstream oss;
    oss << ifs.rdbuf();
    out = oss.str();
    return true;
}

static void serve_client(net::Socket client, fs::path root, std::string who) {
    std::string what = "(no valid request)";
    int status = 400;

    try {
        std::string req;
        char buf[1024];
        while (req.find("\r\n\r\n") == std::string::npos && req.size() < 16384) {
            long long n = net::recv_some(client.get(), buf, sizeof(buf));
            if (n <= 0) break;
            req.append(buf, static_cast<size_t>(n));
        }

        std::istringstream iss(req);
        std::string method, target, version;
        iss >> method >> target >> version;

        if (method != "GET" || target.empty() || target[0] != '/') {
            status = 400;
            send_response(client.get(), 400, "Bad Request",
                          "text/plain; charset=utf-8", "Bad Request\n");
        } else {
            auto qpos = target.find('?');
            if (qpos != std::string::npos) target.erase(qpos);
            what = target;

            std::string clean_target = (target == "/") ? "/index.html" : target;
            fs::path rel = clean_target.substr(1);
            fs::path full = fs::weakly_canonical(root / rel);
            fs::path canon_root = fs::weakly_canonical(root);

            std::string full_str = full.generic_string();
            std::string root_str = canon_root.generic_string();
            if (root_str.back() != '/') root_str.push_back('/');

            if (full_str.compare(0, root_str.size(), root_str) != 0) {
                status = 403;
                send_response(client.get(), 403, "Forbidden",
                              "text/plain; charset=utf-8", "Forbidden\n");
            } else {
                std::string body;
                if (!fs::exists(full) || fs::is_directory(full) || !read_file(full, body)) {
                    status = 404;
                    send_response(client.get(), 404, "Not Found",
                                  "text/plain; charset=utf-8", "Not Found\n");
                } else {
                    status = 200;
                    send_response(client.get(), 200, "OK", mime_type(full), body);
                }
            }
        }
    } catch (const std::exception& e) {
        status = 500;
        what = std::string("error: ") + e.what();
    }

    net::shutdown_send(client.get());
    std::lock_guard<std::mutex> lock(g_log_mutex);
    std::cout << who << "  " << what << "  ->  " << status << std::endl;
}

int main(int argc, char** argv) {
    const char* port = (argc > 1) ? argv[1] : "8080";
    fs::path root = (argc > 2) ? fs::path(argv[2]) : fs::path("www");

    try {
        net::Runtime runtime;
        net::Socket listener = net::tcp_listen(port);
        std::cout << "Web server on http://127.0.0.1:" << port
                  << " serving " << fs::weakly_canonical(root) << std::endl;

        for (;;) {
            sockaddr_storage peer{};
            sock_len_t peer_len = sizeof(peer);
            net::Socket client(accept(listener.get(),
                                      reinterpret_cast<sockaddr*>(&peer), &peer_len));
            if (!client.valid()) continue;

            std::string who = net::peer_name(reinterpret_cast<sockaddr*>(&peer), peer_len);
            std::thread(serve_client, std::move(client), root, std::move(who)).detach();
        }
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << "\n";
        return 1;
    }
}
