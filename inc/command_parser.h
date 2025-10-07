#pragma once
#include <string>
#include <memory>
#include <map>
#include "command.h"

class chat_server; // forward declaration

class command_parser{
private:
    std::map<std::string, std::shared_ptr<ICommand>> commands_;
    chat_server* server_; // to allow myip/myport commands
public:
    command_parser(chat_server* server = nullptr);
    // returns false => exit main loop
    bool parse_and_execute(const std::string& input);
};