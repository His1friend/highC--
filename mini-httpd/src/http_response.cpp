#include "http_response.h"
#include <sys/stat.h>
#include <fstream>
#include <sstream>
#include <ctime>

std::string HttpResponse::to_string() const {
    // TODO: 生成 HTTP 响应字符串
    //
    // 格式：
    //   HTTP/1.1 200 OK\r\n
    //   Content-Type: text/html\r\n
    //   Content-Length: 1234\r\n
    //   Connection: keep-alive\r\n
    //   \r\n
    //   <body>
    //
    // 注意：
    //   1. 每个 header 行以 \r\n 结尾
    //   2. header 和 body 之间有一个空行（\r\n）
    //   3. body 原样拼在后面
    return "";
}

HttpResponse HttpResponse::make_ok(const std::string& body, const std::string& mime) {
    HttpResponse resp;
    resp.set_status(200, "OK");
    resp.set_header("Content-Type", mime);
    resp.set_body(body);
    return resp;
}

HttpResponse HttpResponse::make_404() {
    HttpResponse resp;
    resp.set_status(404, "Not Found");
    resp.set_header("Content-Type", "text/html");
    resp.set_body(R"(<html><body><h1>404 Not Found</h1></body></html>)");
    return resp;
}

HttpResponse HttpResponse::make_500(const std::string& msg) {
    HttpResponse resp;
    resp.set_status(500, "Internal Server Error");
    resp.set_header("Content-Type", "text/html");
    resp.set_body("<html><body><h1>500 " + msg + "</h1></body></html>");
    return resp;
}

void HttpResponse::set_file(const std::string& path, const std::string& mime) {
    // TODO: 读取文件内容设置 body
    //
    // 1. 打开文件（二进制模式）
    // 2. 获取文件大小
    // 3. 读取到 body_
    // 4. 设置 Content-Type 和 Content-Length
    //
    // 注意：
    //   - 大文件应使用 sendfile() 零拷贝，这里先简化为读取到内存
    //   - 生产环境用 mmap + sendfile 避免用户态拷贝
}

std::string HttpResponse::get_mime(const std::string& path) {
    // TODO: 根据扩展名返回 Content-Type
    //
    // .html → text/html
    // .css  → text/css
    // .js   → application/javascript
    // .png  → image/png
    // .jpg  → image/jpeg
    // .json → application/json
    // 默认  → application/octet-stream
    return "application/octet-stream";
}
