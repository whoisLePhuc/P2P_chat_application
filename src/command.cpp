#include "command.h"
#include "connection_manager.h"
#include "connection.h"
#include "utils.h"
#include "chat_server.h"

#include <sys/types.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <unistd.h>
#include <iostream>
#include <memory>
#include <cstring>

// Helper to create socket and connect
static int create_and_connect_socket(const std::string& ip, int port) {
    int fd = ::socket(AF_INET, SOCK_STREAM, 0);
    if (fd < 0) {
        utils::log("socket() failed");
        return -1;
    }

    sockaddr_in addr;
    addr.sin_family = AF_INET;
    addr.sin_port = htons(port);
    if (inet_pton(AF_INET, ip.c_str(), &addr.sin_addr) <= 0) {
        utils::log("inet_pton() failed");
        ::close(fd);
        return -1;
    }

    if (connect(fd, (sockaddr*)&addr, sizeof(addr)) < 0) {
        utils::log("connect() failed to " + ip + ":" + std::to_string(port) + " : " + std::strerror(errno));
        ::close(fd);
        return -1;
    }

    return fd;
}

bool connect_command::execute(const std::vector<std::string>& args) {
    if (args.size() < 2) {
        std::cout << "Usage: connect <IP> <PORT>\n";
        return true;
    }
    std::string ip = args[0];
    int port = std::stoi(args[1]);

    int fd = create_and_connect_socket(ip, port);
    if (fd < 0) {
        std::cout << "Failed to connect to " << ip << ":" << port << "\n";
        return true;
    }

    int id = connection_manager::get_instance().get_next_id();
    auto conn = std::make_shared<connection>(id, fd, ip, port);
    connection_manager::get_instance().add_connection(conn);
    conn->start_receiving();

    std::cout << "[Connected to " << ip << ":" << port << "] ID=" << id << "\n";
    return true;
}

bool list_command::execute(const std::vector<std::string>&) {
    connection_manager::get_instance().list_connections();
    return true;
}

bool send_command::execute(const std::vector<std::string>& args) {
    if (args.size() < 2) {
        std::cout << "Usage: send <ID> <MESSAGE>\n";
        return true;
    }
    int id = std::stoi(args[0]);
    std::string msg;
    for (size_t i = 1; i < args.size(); ++i) {
        if (i > 1) msg += " ";
        msg += args[i];
    }

    auto conn = connection_manager::get_instance().get_connection(id);
    if (!conn) {
        std::cout << "Invalid peer ID.\n";
        return true;
    }

    if (!conn->send_message(msg)) {
        std::cout << "Failed to send message to ID=" << id << "\n";
    }
    return true;
}

bool terminate_command::execute(const std::vector<std::string>& args) {
    if (args.size() < 1) {
        std::cout << "Usage: terminate <ID>\n";
        return true;
    }
    int id = std::stoi(args[0]);
    connection_manager::get_instance().remove_connection(id);
    std::cout << "Terminated connection " << id << "\n";
    return true;
}

// These commands require ChatServer context to print server IP/port.
// We will set them in CommandParser with lambda capture of server pointer.
// For now they are placeholders and can be overridden by CommandParser.
bool my_ip_command::execute(const std::vector<std::string>&) {
    std::cout << "myip command not bound\n";
    return true;
}
bool my_port_command::execute(const std::vector<std::string>&) {
    std::cout << "myport command not bound\n";
    return true;
}

bool help_command::execute(const std::vector<std::string>&) {
    std::cout << "Commands:\n";
    std::cout << " connect <IP> <PORT>\n";
    std::cout << " list\n";
    std::cout << " send <ID> <MESSAGE>\n";
    std::cout << " terminate <ID>\n";
    std::cout << " myip\n";
    std::cout << " myport\n";
    std::cout << " help\n";
    std::cout << " exit\n";
    return true;
}

bool exit_command::execute(const std::vector<std::string>&) {
    return false;
}