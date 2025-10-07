#pragma once
#include <string>
#include <atomic>
#include <thread>

class chat_server{
private:
    std::string ip_;
    int port_;
    int server_fd_;
    std::thread listen_thread_;
    std::atomic<bool> running_;

    void listen_loop();
public:
    chat_server(const std::string& ip, int port);
    ~chat_server();

    // Return true if successfully started listening
    bool start_listening();
    void stop();

    std::string get_ip() const { return ip_; }
    int get_port() const { return port_; }
};