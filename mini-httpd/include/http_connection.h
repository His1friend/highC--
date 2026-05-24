#pragma once

#include "buffer.h"
#include "http_parser.h"
#include "http_response.h"
#include <memory>

class Server;

/**
 * HttpConnection — 单个 HTTP 连接的状态机
 *
 * 生命周期：
 *   READ → PROCESS → WRITE → (Keep-Alive?) → READ | CLOSE
 *
 * 关键设计：
 *   1. 非阻塞 I/O：用 Buffer 缓存不完整的数据
 *   2. HTTP 解析是纯 CPU 操作，提交到线程池
 *   3. 写响应时如果一次写不完，注册 EPOLLOUT 事件
 *   4. 支持 Connection: keep-alive（复用连接）
 */
class HttpConnection {
public:
    enum ConnState { READING, PROCESSING, WRITING, CLOSING };

    explicit HttpConnection(int fd);
    ~HttpConnection();

    HttpConnection(const HttpConnection&)            = delete;
    HttpConnection& operator=(const HttpConnection&) = delete;

    int  fd()       const { return fd_; }
    ConnState state() const { return state_; }

    // 处理可读事件 → 读数据 → 解析 HTTP
    // 返回 true 表示需要提交到线程池处理
    bool handle_read();

    // 处理可写事件 → 发送响应
    // 返回 true 表示写操作完成（可以重新监听读）
    bool handle_write();

    // 线程池回调：生成 HTTP 响应
    void process();

    // 是否需要监听可写事件
    bool want_write() const { return state_ == WRITING; }

    // 是否需要关闭连接
    bool should_close() const { return state_ == CLOSING; }

private:
    int        fd_;
    ConnState  state_ = READING;
    Buffer     read_buf_;
    Buffer     write_buf_;
    HttpParser parser_;
    HttpRequest  request_;
    HttpResponse response_;
    bool       keep_alive_ = false;
};
