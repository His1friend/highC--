#include "server.h"
#include <sys/socket.h>
#include <netinet/in.h>
#include <netinet/tcp.h>
#include <arpa/inet.h>
#include <fcntl.h>
#include <unistd.h>
#include <cstring>
#include <iostream>

// 设置 fd 为非阻塞
static int set_nonblocking(int fd) {
    int flags = fcntl(fd, F_GETFL, 0);
    if (flags < 0) return -1;
    return fcntl(fd, F_SETFL, flags | O_NONBLOCK);
}

Server::Server(const std::string& ip, int port,
               const std::string& root_dir, int thread_num)
    : ip_(ip), port_(port), root_dir_(root_dir), pool_(thread_num)
{
    init_listen_socket();
}

Server::~Server() {
    if (listen_fd_ >= 0) close(listen_fd_);
}

void Server::init_listen_socket() {
    // TODO: 创建监听 socket
    //
    // 1. socket(AF_INET, SOCK_STREAM | SOCK_NONBLOCK, 0)
    //    或 socket() + set_nonblocking()
    // 2. 设置 SO_REUSEADDR（快速重启，避免 TIME_WAIT 占用端口）
    //    设置 SO_REUSEPORT（多进程/多线程绑定同一端口，负载均衡）
    // 3. bind(ip_, port_)
    // 4. listen(SOMAXCONN) 或 listen(128)
    // 5. epoller_.add_fd(listen_fd_, EPOLLIN, false)  ← listen fd 不用 oneshot
    //
    // 关键参数：
    //   SO_REUSEADDR：重启时立即绑定（即使有 TIME_WAIT 连接）
    //   TCP_NODELAY：禁用 Nagle 算法（减少小包延迟）
    //   SOMAXCONN：系统最大 backlog（/proc/sys/net/core/somaxconn）
}

void Server::handle_accept() {
    // TODO: 接受新连接
    //
    // ET 模式下必须循环 accept：
    // while (true) {
    //     struct sockaddr_in client_addr;
    //     socklen_t len = sizeof(client_addr);
    //     int client_fd = accept4(listen_fd_, (struct sockaddr*)&client_addr,
    //                             &len, SOCK_NONBLOCK | SOCK_CLOEXEC);
    //     if (client_fd < 0) {
    //         if (errno == EAGAIN || errno == EWOULDBLOCK) break;  // 没有更多连接
    //         break;
    //     }
    //
    //     // 设置 TCP_NODELAY（禁用 Nagle，降低延迟）
    //     // 创建 HttpConnection，加入 epoll 监听 EPOLLIN
    //     // 设置 60 秒超时定时器
    // }
    //
    // 关键：accept4 直接设置 SOCK_NONBLOCK，避免两次系统调用
}

void Server::handle_read(int fd) {
    // TODO: 处理已建立连接的读事件
    //
    // 1. 从 connections_ 找到 HttpConnection
    // 2. conn->handle_read() 读数据并解析
    // 3. 如果返回 true（解析完成）：
    //    pool_.submit([this, fd] {
    //        auto it = connections_.find(fd);
    //        if (it != connections_.end()) {
    //            it->second->process();
    //        }
    //    });
    // 4. 如果连接需要关闭，调用 close_connection
    //
    // 难点：线程安全问题
    //   - process() 在工作线程中执行
    //   - 主线程可能同时收到该连接的新事件
    //   - 这里简化处理：process 只生成响应，不操作共享状态
}

void Server::handle_write(int fd) {
    // TODO: 处理已建立连接的写事件
    //
    // 1. conn->handle_write() 尝试发送数据
    // 2. 如果发送完成且 keep-alive：
    //    - 重置连接状态
    //    - 重新监听 EPOLLIN
    //    - 刷新超时定时器
    // 3. 如果连接需要关闭，调用 close_connection
}

void Server::close_connection(int fd) {
    // TODO: 关闭连接
    // 1. 从 epoll 中移除
    // 2. 从 timer 中移除
    // 3. 从 connections_ 中移除（unique_ptr 自动 close fd）
}

void Server::start() {
    // TODO: 主事件循环
    //
    // running_ = true;
    // while (running_) {
    //     int timeout = timer_.next_timeout_ms();
    //     int n = epoller_.wait(timeout);
    //
    //     for (int i = 0; i < n; ++i) {
    //         int fd = epoller_.get_fd(i);
    //
    //         if (fd == listen_fd_) {
    //             // 新连接
    //             handle_accept();
    //         } else {
    //             if (epoller_.is_error(i) || epoller_.is_eof(i)) {
    //                 close_connection(fd);
    //                 continue;
    //             }
    //             if (epoller_.is_readable(i)) {
    //                 handle_read(fd);
    //             }
    //             if (epoller_.is_writable(i)) {
    //                 handle_write(fd);
    //             }
    //         }
    //     }
    //
    //     // 处理超时
    //     timer_.tick();
    // }
}

void Server::shutdown() {
    running_ = false;
}
