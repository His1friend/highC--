#include "http_parser.h"
#include <cstring>
#include <algorithm>

// 工具函数：按分隔符分割字符串
static std::pair<std::string, std::string>
split(const std::string& str, char delim) {
    auto pos = str.find(delim);
    if (pos == std::string::npos) return {str, ""};
    return {str.substr(0, pos), str.substr(pos + 1)};
}

// 去除首尾空白
static std::string trim(const std::string& str) {
    auto start = str.find_first_not_of(" \t");
    auto end   = str.find_last_not_of(" \t");
    return (start == std::string::npos) ? "" : str.substr(start, end - start + 1);
}

bool HttpParser::parse_request_line(const std::string& line, HttpRequest& req) {
    // TODO: 解析请求行 "GET /index.html HTTP/1.1"
    //
    // 1. 用空格分割，得到 method / path / version
    // 2. 验证 method 在 {GET, HEAD, POST} 中
    // 3. path 要做安全检查（防止目录穿越 ../ 攻击）
    // 4. 设置 state_ = HEADERS
    return false;
}

bool HttpParser::parse_header_line(const std::string& line, HttpRequest& req) {
    // TODO: 解析一个请求头 "Host: example.com"
    //
    // 1. 用 ':' 分割 key: value
    // 2. key 转小写以便统一处理
    // 3. value 去掉首尾空白
    // 4. 空行 → state_ = (Content-Length>0 ? BODY : DONE)
    // 5. 记录 Connection: keep-alive
    return false;
}

bool HttpParser::parse(const char* data, size_t len, HttpRequest& request) {
    // TODO: HTTP 解析状态机
    //
    // 核心难点——粘包/拆包处理：
    //   一次 read 可能收到 3 种情况：
    //     情况A: "GET / HTTP/1.1\r\nHost: ...\r\n\r\n"          ← 完整请求
    //     情况B: "GET / HTTP/1.1\r\nHo"                          ← 头不完整
    //     情况C: "GET / HTTP/1.1\r\n...\r\n\r\nGET /a HTTP/1.1\r\n..." ← 粘包
    //
    // 解析策略：
    //   - REQUEST_LINE 阶段：找 \r\n，解析请求行
    //   - HEADERS 阶段：逐行找 \r\n，遇到空行结束
    //   - BODY 阶段：等待 Content-Length 指定的字节数
    //   - DONE：返回 true，调用方处理完调用 reset()
    //
    // 提示：Buffer 可能不包含完整的行，此时返回 false 等待更多数据
    return false;
}
