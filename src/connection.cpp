#include "connection_manager.h"
#include "connection.h"
#include "utils.h"
#include <iostream>
#include <unistd.h>
#include <sys/socket.h>
#include <cstring>

constexpr size_t BUFSIZE = 4096;

connection:: connection(int id, int socket_fd, const std::string& ip, int port)
    : id_(id), socket_fd_(socket_fd), ip_(ip), port_(port), active_(true) {}

connection::~connection() {
    close();
}

void connection::receive_loop(){
    char buf[BUFSIZE];
    while (active_) {
        ssize_t n = ::recv(socket_fd_, buf, sizeof(buf) - 1, 0);
        if (n > 0) {
            buf[n] = '\0';
            std::string msg(buf);
            // Print incoming message
            std::cout << "\n[From " << id_ << " (" << ip_ << ":" << port_ << ")] " << msg << "\n> ";
            std::cout.flush();
        } else if (n == 0) {
            utils::log("Peer disconnected ID=" + std::to_string(id_));
            break;
        } else {
            utils::log("recv() error on ID=" + std::to_string(id_) + " : " + std::strerror(errno));
            break;
        }
    }
    // clean up: remove self from manager
    active_ = false;
    ::shutdown(socket_fd_, SHUT_RDWR);
    ::close(socket_fd_);
    socket_fd_ = -1;
    connection_manager::get_instance().remove_connection(id_);
}

void connection::start_receiving(){
    recv_thread_ = std::thread(&connection::receive_loop, this);
}

bool connection::send_message(const std::string& msg){
    if (!active_ || socket_fd_ < 0) return false;
    ssize_t total = 0;
    ssize_t len = static_cast<ssize_t>(msg.size());
    const char* data = msg.c_str();
    while (total < len) {
        ssize_t sent = ::send(socket_fd_, data + total, len - total, 0);
        if (sent <= 0) {
            utils::log("send() failed to ID=" + std::to_string(id_));
            return false;
        }
        total += sent;
    }
    return true; 
}

void connection::close(){
    if (!active_) return;
    active_ = false;
    if (socket_fd_ >= 0) {
        ::shutdown(socket_fd_, SHUT_RDWR);
        ::close(socket_fd_);
        socket_fd_ = -1;
    }
    if (recv_thread_.joinable()) recv_thread_.join();
    utils::log("Connection " + std::to_string(id_) + " closed.");
}

int connection::get_id() const {
    return id_;
}

std::string connection::get_ip() const {
    return ip_;
}

int connection::get_port() const {
    return port_;
}