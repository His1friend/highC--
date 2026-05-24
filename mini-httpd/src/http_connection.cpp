#include "http_connection.h"
#include "server.h"
#include <unistd.h>
#include <iostream>

HttpConnection::HttpConnection(int fd) : fd_(fd) {}

HttpConnection::~HttpConnection() {
    if (fd_ >= 0) {
        close(fd_);
    }
}

bool HttpConnection::handle_read() {
    // TODO: 处理可读事件
    //
    // 流程：
    // 1. read_buf_.read_from_fd(fd_) 读取数据
    //    - 返回 0：对端关闭 → state_ = CLOSING，return false
    //    - 返回 -1：读取错误 → state_ = CLOSING，return false
    //    - 返回 >0：成功读取，继续
    //
    // 2. parser_.parse(data, len, request_) 尝试解析
    //    - 解析完成（DONE）：state_ = PROCESSING，return true（需要提交线程池）
    //    - 解析错误：发 400 响应，state_ = WRITING
    //    - 未完成：等待更多数据，return false
    return false;
}

bool HttpConnection::handle_write() {
    // TODO: 处理可写事件
    //
    // 1. write_buf_.write_to_fd(fd_) 发送数据
    // 2. 如果全部发送完毕：
    //    - keep_alive_ 且正常：reset 状态，重新监听 EPOLLIN
    //    - 否则：state_ = CLOSING
    // 3. 如果没发完：重新注册 EPOLLOUT（或使用 oneshot 重新 add）
    return false;
}

void HttpConnection::process() {
    // TODO: 生成 HTTP 响应（在线程池中执行）
    //
    // 1. 检查请求路径（防目录穿越）
    // 2. 区分静态文件 vs API 路由
    // 3. 构建响应字符串
    // 4. write_buf_.append(response.to_string())
    //
    // 关键：这里不要直接 write fd！
    //   只生成响应字符串放到 write_buf_，
    //   由主线程 event loop 在 EPOLLOUT 时发送
}
