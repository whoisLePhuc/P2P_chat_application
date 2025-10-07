#include "connection_manager.h"
#include "chat_server.h"
#include "command_parser.h"
#include <iostream>

int main(int argc, char* argv[]) {
    if(argc != 3){
        std::cout<< "Usage: ./chat_app <IP_ADDRESS> <PORT>\n";
        return -1;
    }
    std::string ip = argv[1];
    int port = std::stoi(argv[2]);

    chat_server server(ip, port);
    if (!server.start_listening()) {
        std::cerr << "[ERROR] Failed to start server\n";
        return -1;
    }

    std::cout << "[INFO] Chat P2P started at " << ip << ":" << port << std::endl;
    std::cout << "Type 'help' to list commands.\n";

    command_parser parser(&server);
    std::string input;

    // Main CLI loop
    while (true){
        std::cout << "> ";
        std::getline(std::cin, input);
        if(!parser.parse_and_execute(input)){
            break;
        }
    }

    std::cout << "[INFO] Exiting... closing all connections.\n";
    server.stop();
    connection_manager::get_instance().close_all();
    return 0;
}