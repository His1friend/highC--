# highC++ — 高并发服务器 + Qt 学习项目

## 学习路线

### 阶段一：mini-httpd（当前）
从零实现一个基于 epoll + 线程池的高性能 HTTP 静态文件服务器。

### 阶段二：System Monitor
Qt 桌面应用，实时系统资源监控面板。

### 阶段三：分布式聊天系统
高并发 TCP 聊天服务器 + Qt 桌面客户端。

### 阶段四：实时数据推送平台
WebSocket 推送服务器 + Qt 可视化面板。

## 构建

```bash
cd mini-httpd && mkdir build && cd build
cmake .. && make -j$(nproc)
./mini-httpd 8080 /var/www
```
