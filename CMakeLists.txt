cmake_minimum_required(VERSION 3.16)
project(p2p_chat VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(PROJECT_SOURCES
    main.cpp
    src/chat_server.cpp
    src/command_parser.cpp
    src/command.cpp
    src/connection_manager.cpp
    src/connection.cpp
    src/utils.cpp
)

add_executable(p2p_chat ${PROJECT_SOURCES})

target_include_directories(p2p_chat PRIVATE ${CMAKE_SOURCE_DIR}/inc)

target_compile_options(p2p_chat PRIVATE
    -Wall
    -Wextra
    -Wpedantic
)