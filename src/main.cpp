#include "server.h"
#include <iostream>

int main(int argc, char* argv[]) {
    int port = 8080;
    std::string docroot = "www";
    int threads = 4;

    if (argc >= 2) port = std::stoi(argv[1]);
    if (argc >= 3) docroot = argv[2];
    if (argc >= 4) threads = std::stoi(argv[3]);

    try {
        HttpServer server(port, docroot, threads);
        std::cout << "[INFO] Starting server on port " << port 
                  << " with docroot '" << docroot 
                  << "' and " << threads << " worker threads.\n";
        server.serve_forever();
    } catch (const std::exception& ex) {
        std::cerr << "[FATAL] " << ex.what() << std::endl;
        return 1;
    }
    return 0;
}
