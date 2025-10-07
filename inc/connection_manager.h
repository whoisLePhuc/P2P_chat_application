#pragma once
#include "connection.h"
#include <map>
#include <mutex>
#include <memory>

class connection_manager{
private:
    std::map<int, std::shared_ptr<connection>> connections_;
    mutable std::mutex mtx_;
    int next_id_;   

    connection_manager(); // private constructor for singleton pattern
public:
    connection_manager(const connection_manager&) = delete;
    connection_manager& operator=(const connection_manager&) = delete;

    static connection_manager& get_instance();

    int get_next_id();

    void add_connection(std::shared_ptr<connection> conn);
    void remove_connection(int id);
    std::shared_ptr<connection> get_connection(int id);
    void list_connections() const;
    void close_all();
};