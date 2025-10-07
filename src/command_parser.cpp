#include "command_parser.h"
#include "chat_server.h"
#include "utils.h"
#include <iostream>

command_parser::command_parser(chat_server* server) : server_(server) {
    commands_["connect"] = std::make_shared<connect_command>();
    commands_["list"] = std::make_shared<list_command>();
    commands_["send"] = std::make_shared<send_command>();
    commands_["terminate"] = std::make_shared<terminate_command>();
    commands_["help"] = std::make_shared<help_command>();
    commands_["exit"] = std::make_shared<exit_command>();

    // bind myip/myport to lambdas that capture server via small wrapper commands
    struct my_ip_cmd : public ICommand {
        chat_server* srv;
        my_ip_cmd(chat_server* s): srv(s) {}
        bool execute(const std::vector<std::string>&) override {
            if (srv) std::cout << srv->get_ip() << "\n";
            else std::cout << "Server not available\n";
            return true;
        }
    };
    struct my_port_cmd : public ICommand {
        chat_server* srv;
        my_port_cmd (chat_server* s): srv(s) {}
        bool execute(const std::vector<std::string>&) override {
            if (srv) std::cout << srv->get_port() << "\n";
            else std::cout << "Server not available\n";
            return true;
        }
    };

    commands_["myip"] = std::make_shared<my_ip_cmd>(server_);
    commands_["myport"] = std::make_shared<my_port_cmd >(server_);
}

bool command_parser::parse_and_execute(const std::string& input) {
    auto tokens = utils::split(input, ' ');
    if (tokens.empty()) return true;

    std::string cmd = tokens[0];
    tokens.erase(tokens.begin());

    auto it = commands_.find(cmd);
    if (it == commands_.end()) {
        std::cout << "Unknown command. Type 'help' for list.\n";
        return true;
    }

    bool keep_running = it->second->execute(tokens);
    return keep_running;
}