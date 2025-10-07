#pragma once
#include <string>
#include <atomic>
#include <thread>

class connection{
private:
    int id_;
    int socket_fd_;
    std::string ip_;
    int port_;
    std::thread recv_thread_;
    std::atomic<bool> active_;

    void receive_loop();
public:
    connection(int id, int socket_fd, const std::string& ip, int port);
    ~connection();

    int get_id() const;
    std::string get_ip() const;
    int get_port() const;
    
    bool send_message(const std::string& msg);
    void start_receiving();
    void close();
};
