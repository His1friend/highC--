#include "buffer.h"
#include <sys/socket.h>
#include <unistd.h>
#include <cerrno>

void Buffer::ensure_writable(size_t len) {
    // TODO: 确保可写空间 >= len
    // 如果不够，扩容 buf_
    // 进阶优化：如果 read_idx_ > buf_.size()/2，把数据前移而不是扩容
    //   （避免 buffer 无限增长）
}

ssize_t Buffer::read_from_fd(int fd) {
    // TODO: 从 fd 读取数据到 buffer
    //
    // 关键：ET 模式下必须循环读取直到返回 -1 且 errno==EAGAIN/EWOULDBLOCK
    // 返回读取的总字节数，0 表示对端关闭，-1 表示错误
    //
    // 伪代码：
    // ssize_t total = 0;
    // while (true) {
    //     ensure_writable(4096);
    //     ssize_t n = ::recv(fd, write_begin(), writable_bytes(), 0);
    //     if (n > 0) {
    //         has_written(n);
    //         total += n;
    //     } else if (n == 0) {
    //         break;  // 对端关闭
    //     } else {
    //         if (errno == EAGAIN || errno == EWOULDBLOCK) break;  // 读完了
    //         return -1;  // 错误
    //     }
    // }
    // return total;
    return 0;
}

ssize_t Buffer::write_to_fd(int fd) {
    // TODO: 把可读数据写入 fd
    // 使用 ::send() 或 ::write()
    // 非阻塞模式下可能只写入部分数据
    // 返回实际写入字节数，调用方根据返回值调用 has_read()
    return 0;
}

void Buffer::append(const char* data, size_t len) {
    // TODO: 追加数据到写缓冲区
    // 1. 确保有足够空间
    // 2. 复制数据
    // 3. 更新 write_idx_
}

const char* Buffer::find_crlf() const {
    // TODO: 在可读数据中查找 "\r\n"
    // 返回指向 \r 的指针，未找到返回 nullptr
    // 提示：可以用 memmem 或自己写循环
    return nullptr;
}
