#pragma once
#include <string>
#include <vector>
#include <thread>
#include <mutex>
#include <condition_variable>
#include <queue>

class ThreadPool {
public:
    explicit ThreadPool(size_t n);
    ~ThreadPool();
    void submit(int client_fd);

private:
    void worker_loop();
    std::vector<std::thread> workers_;
    std::mutex mtx_;
    std::condition_variable cv_;
    std::queue<int> jobs_;
    bool stopping_ = false;
};

class HttpServer {
public:
    HttpServer(int port, std::string docroot, int workers);
    ~HttpServer();
    void serve_forever();

private:
    void handle_client(int client_fd);
    std::string build_http_response(const std::string& path, bool& ok);
    static std::string url_decode(const std::string& s);
    static std::string sanitize_path(const std::string& path);

    int port_;
    std::string docroot_;
    int listen_fd_ = -1;
    ThreadPool pool_;
};
