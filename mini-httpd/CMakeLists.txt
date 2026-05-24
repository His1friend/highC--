cmake_minimum_required(VERSION 3.16)
project(mini-httpd VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wall -Wextra -O2 -g")

# 查找依赖
find_package(Threads REQUIRED)

# 源文件
set(SOURCES
    src/main.cpp
    src/server.cpp
    src/epoller.cpp
    src/thread_pool.cpp
    src/buffer.cpp
    src/timer.cpp
    src/http_parser.cpp
    src/http_response.cpp
    src/http_connection.cpp
)

# 可执行文件
add_executable(mini-httpd ${SOURCES})

target_include_directories(mini-httpd PRIVATE include)
target_link_libraries(mini-httpd PRIVATE Threads::Threads)

# 安装
install(TARGETS mini-httpd RUNTIME DESTINATION bin)
