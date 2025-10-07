#pragma once
#include <string>
#include <vector>

class ICommand{
public:
    virtual ~ICommand() = default;
    // return false to indicate program should exit main loop
    virtual bool execute(const std::vector<std::string>& args) = 0;
};

class connect_command : public ICommand{
private:
    // pointer to server in case needed
public:
    bool execute(const std::vector<std::string>& args) override;
};

class list_command : public ICommand{
public:
    bool execute(const std::vector<std::string>& args) override;
};

class send_command : public ICommand{
public:
    bool execute(const std::vector<std::string>& args) override;
};

class terminate_command : public ICommand {
public:
    bool execute(const std::vector<std::string>& args) override;
};

class my_ip_command : public ICommand {
private:
public:
    bool execute(const std::vector<std::string>& args) override;
};

class my_port_command : public ICommand {
public:
    bool execute(const std::vector<std::string>& args) override;
};

class help_command : public ICommand {
public:
    bool execute(const std::vector<std::string>& args) override;
};

class exit_command : public ICommand{
public:
    bool execute(const std::vector<std::string>& args) override;
};