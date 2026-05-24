#include "timer.h"
#include <sys/time.h>
#include <algorithm>

static int64_t now_ms() {
    struct timeval tv;
    gettimeofday(&tv, nullptr);
    return static_cast<int64_t>(tv.tv_sec) * 1000 + tv.tv_usec / 1000;
}

void TimerHeap::add_timer(int fd, int64_t timeout_ms, TimeoutCallback cb) {
    // TODO: 添加定时器
    //
    // TimerNode node;
    // node.expire_ms = now_ms() + timeout_ms;
    // node.fd = fd;
    // node.cb = std::move(cb);
    // heap_.push(node);
    //
    // 注意：如果 fd 已存在，需要先 remove 再 add（或直接 refresh）
}

void TimerHeap::refresh(int fd, int64_t new_timeout_ms) {
    // TODO: 刷新定时器
    // 方法：先移除旧节点（加标记或重建堆），再添加新节点
    //
    // 简化实现：直接 add，旧节点超时时检测 fd_map 是否已更新
    // 更严谨：重建堆（O(n) 但对学习来说足够）
}

void TimerHeap::remove_timer(int fd) {
    // TODO: 移除定时器
    // 简化：从 fd_map_ 中删除记录
    // 旧节点超时时检测到 fd 不在 map 中，跳过回调
}

void TimerHeap::tick() {
    // TODO: 处理到期定时器
    //
    // int64_t now = now_ms();
    // while (!heap_.empty() && heap_.top().expire_ms <= now) {
    //     auto node = heap_.top(); heap_.pop();
    //     // 检查是否已被移除/刷新
    //     auto it = fd_map_.find(node.fd);
    //     if (it != fd_map_.end() && it->second == /* 预期版本 */) {
    //         node.cb();  // 触发超时回调
    //     }
    // }
    // fd_map_.erase(node.fd);
}

int TimerHeap::next_timeout_ms() {
    // TODO: 返回距离下一个定时器的毫秒数
    // 用于 epoll_wait 的超时参数（避免在没事件时无限等待）
    if (heap_.empty()) return -1;
    int64_t delta = heap_.top().expire_ms - now_ms();
    return delta < 0 ? 0 : static_cast<int>(delta);
}
