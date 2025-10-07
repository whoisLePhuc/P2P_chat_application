#include "connection_manager.h"
#include "utils.h"
#include <iostream>
#include <mutex>

// Initialize next_id_ to 1
connection_manager::connection_manager() : next_id_(0) {}

connection_manager& connection_manager::get_instance() {
    static connection_manager instance;
    return instance;
}

int connection_manager::get_next_id() {
    std::lock_guard<std::mutex> lock(mtx_);
    return next_id_++;
}

void connection_manager::add_connection(std::shared_ptr<connection> conn) {
    std::lock_guard<std::mutex> lock(mtx_);
    connections_[conn->get_id()] = conn;
}

void connection_manager::remove_connection(int id) {
    std::lock_guard<std::mutex> lock(mtx_);
    auto it = connections_.find(id);
    if (it != connections_.end()) {
        it->second->close();
        connections_.erase(it);
        std::cout << "[Connection Manager] Removed connection " << id << ".\n";
    } else {
        std::cout << "[Connection Manager] Connection " << id << " not found.\n";
    }
}

std::shared_ptr<connection> connection_manager::get_connection(int id) {
    std::lock_guard<std::mutex> lock(mtx_);
    auto it = connections_.find(id);
    if (it != connections_.end()) {
        return it->second;
    }
    return nullptr;
}

void connection_manager::list_connections() const {
    std::lock_guard<std::mutex> lock(mtx_);
    std::cout << "ID | IP Address    | Port\n";
    std::cout << "-----------------------------\n";
    for (const auto& kv : connections_) {
        auto conn = kv.second;
        std::cout << kv.first << " | " << conn->get_ip() << " | " << conn->get_port() << "\n";
    }
}

void connection_manager::close_all() {
    std::lock_guard<std::mutex> lock(mtx_);
    for (auto& kv : connections_) {
        if (kv.second) kv.second->close();
    }
    connections_.clear();
}