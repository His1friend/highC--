#include "thread_pool.h"
#include <iostream>

ThreadPool::ThreadPool(size_t num_threads) {
    // TODO: 创建 num_threads 个工作线程
    //
    // 每个线程的执行逻辑：
    //   1. 获取锁，等待条件变量（有任务或 stop_）
    //   2. 取出队首任务
    //   3. 释放锁，执行任务
    //   4. 回到第 1 步
    //
    // 伪代码：
    // for (size_t i = 0; i < num_threads; ++i) {
    //     workers_.emplace_back([this] {
    //         while (true) {
    //             std::function<void()> task;
    //             {
    //                 std::unique_lock<std::mutex> lock(mutex_);
    //                 cv_.wait(lock, [this] { return stop_ || !tasks_.empty(); });
    //                 if (stop_ && tasks_.empty()) return;
    //                 task = std::move(tasks_.front());
    //                 tasks_.pop();
    //             }
    //             task();
    //         }
    //     });
    // }
}

ThreadPool::~ThreadPool() {
    // TODO: 优雅关闭线程池
    // 1. 设置 stop_ = true
    // 2. 唤醒所有线程
    // 3. join 所有线程
}
