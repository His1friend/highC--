#include "server.h"
#include <iostream>
#include <csignal>
#include <cstdlib>

// 全局 server 指针，用于信号处理
static Server* g_server = nullptr;

static void signal_handler(int sig) {
    if (sig == SIGINT || sig == SIGTERM) {
        std::cout << "\n[mini-httpd] Shutting down..." << std::endl;
        if (g_server) g_server->shutdown();
    }
}

static void print_usage(const char* prog) {
    std::cout << "Usage: " << prog << " <port> <root_dir> [threads]\n"
              << "  port      - 监听端口 (如 8080)\n"
              << "  root_dir  - 静态文件目录 (如 /var/www)\n"
              << "  threads   - 线程池大小 (默认 4)\n"
              << "\nExample: " << prog << " 8080 ./www 8\n";
}

int main(int argc, char* argv[]) {
    // TODO: 解析命令行参数并启动服务器
    //
    // 1. 检查参数数量
    // 2. 解析 port / root_dir / threads
    // 3. 注册 SIGINT/SIGTERM 信号处理
    // 4. 创建 Server 实例
    // 5. g_server = &server;
    // 6. server.start();
    //
    // 示例：
    // if (argc < 3) { print_usage(argv[0]); return 1; }
    // int port = std::stoi(argv[1]);
    // std::string root = argv[2];
    // int threads = (argc > 3) ? std::stoi(argv[3]) : 4;
    //
    // std::cout << "[mini-httpd] Listening on 0.0.0.0:" << port
    //           << " root=" << root << " threads=" << threads << std::endl;
    //
    // signal(SIGINT, signal_handler);
    // signal(SIGTERM, signal_handler);
    //
    // Server server("0.0.0.0", port, root, threads);
    // g_server = &server;
    // server.start();

    std::cout << "=== mini-httpd: 高性能 HTTP 服务器 ===\n";
    std::cout << "TODO: 实现 main() 启动逻辑\n";
    std::cout << "提示: 回到代码中，按 TODO 指引逐个实现组件\n";

    if (argc < 3) {
        print_usage(argv[0]);
        return 1;
    }
    return 0;
}
