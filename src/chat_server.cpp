#include "chat_server.h"
#include "connection_manager.h"
#include "connection.h"
#include "utils.h"

#include <sys/types.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <unistd.h>
#include <cstring>
#include <iostream>

chat_server::chat_server(const std::string& ip, int port)
    : ip_(ip), port_(port), running_(false) {
}

chat_server::~chat_server() {
    stop();
}

bool chat_server::start_listening(){
    server_fd_ = ::socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd_ < 0) {
        utils::log("socket() failed");
        return false;
    }
    int opt = 1;
    if (setsockopt(server_fd_, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt)) < 0) {
        utils::log("setsockopt() failed");
    }
    sockaddr_in addr;
    addr.sin_family = AF_INET;
    addr.sin_port = htons(port_);
    if (inet_pton(AF_INET, ip_.c_str(), &addr.sin_addr) <= 0) {
        utils::log("inet_pton() invalid IP");
        ::close(server_fd_);
        return false;
    }
    if (bind(server_fd_, (sockaddr*)&addr, sizeof(addr)) < 0) {
        utils::log("bind() failed");
        ::close(server_fd_);
        return false;
    }
    if (listen(server_fd_, 10) < 0) {
        utils::log("listen() failed");
        ::close(server_fd_);
        return false;
    }
    running_ = true;
    listen_thread_ = std::thread(&chat_server::listen_loop, this);
    return true;
}

void chat_server::listen_loop() {
    utils::log("Server listening...");
    while (running_) {
        sockaddr_in clientAddr;
        socklen_t len = sizeof(clientAddr);
        int client_fd = accept(server_fd_, (sockaddr*)&clientAddr, &len);
        if (client_fd < 0) {
            if (running_) utils::log("accept() failed");
            break;
        }
        char client_ip[INET_ADDRSTRLEN];
        inet_ntop(AF_INET, &clientAddr.sin_addr, client_ip, sizeof(client_ip));
        int client_port = ntohs(clientAddr.sin_port);

        int id = connection_manager::get_instance().get_next_id();
        auto conn = std::make_shared<connection>(id, client_fd, std::string(client_ip), client_port);
        connection_manager::get_instance().add_connection(conn);
        conn->start_receiving();

        utils::log("Accepted connection from " + std::string(client_ip) + ":" + std::to_string(client_port)
                   + " assigned ID=" + std::to_string(id));
    }
}

void chat_server::stop(){
    running_ = false;
    if (server_fd_ >= 0) {
        ::shutdown(server_fd_, SHUT_RDWR);
        ::close(server_fd_);
        server_fd_ = -1;
    }
    if (listen_thread_.joinable()) listen_thread_.join();
    utils::log("ChatServer stopped.");
}

