# Mini HTTP Server (C++)

A tiny multithreaded HTTP server written in **C++17** using POSIX sockets.  
It serves static files from a document root and demonstrates concepts relevant to systems programming roles:
- TCP sockets, file descriptors
- Request parsing for basic `GET` requests
- Thread-per-connection model (detached threads)
- Path sanitization, MIME types, and simple error handling

> For interview readiness, the code keeps things readable and compact rather than hyper-optimized.

## Build

Requires Linux (or WSL) and `g++`:

```bash
make
```

## Run

```bash
./server 8080 www 4
#       ^port ^docroot ^worker-count (not strictly used with detached threads)
```

Open in browser:

```
http://localhost:8080/
```

## Project Layout

```
mini-http-server/
 ├── src/
 │   ├── main.cpp
 │   ├── server.cpp
 │   └── server.h
 ├── www/
 │   └── index.html
 ├── Makefile
 └── README.md
```

## Notes

- Safe against simple path traversal via `sanitize_path`.
- Returns `200 OK` for found files and `404 Not Found` otherwise.
- Extend by adding proper thread pool job functions, keep-alive, HTTP/1.1 headers, and epoll-based loop.
