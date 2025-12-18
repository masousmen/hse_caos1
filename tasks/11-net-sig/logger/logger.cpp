#include <arpa/inet.h>
#include <csignal>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <netinet/in.h>
#include <ostream>
#include <sys/socket.h>
#include <unistd.h>

int main(int argc, char* argv[]) {
    if (argc < 2) {
        return 1;
    }
    auto udp_port = atoi(argv[1]);
    signal(SIGTERM, [](int) {
        exit(0);
    });

    struct sockaddr_in6 addr{};

    addr.sin6_addr = in6addr_any;
    addr.sin6_family = AF_INET6;
    addr.sin6_port = htons(udp_port);
    int fd = socket(AF_INET6, SOCK_DGRAM, 0);
    if (fd < 0) {
        return 1;
    }
    if (bind(fd, reinterpret_cast<struct sockaddr*>(&addr), sizeof(addr)) < 0) {
        close(fd);
        return 1;
    }
    char buffer[1025];
    while (true) {
        struct sockaddr_storage tmp{};

        socklen_t addr_len = sizeof(tmp);
        ssize_t r =
            recvfrom(fd, buffer, 1024, 0,
                     reinterpret_cast<struct sockaddr*>(&tmp), &addr_len);
        if (r < 0) {
            break;
        }
        char ip[1024];
        int port = 0;
        if (tmp.ss_family == AF_INET6) {
            if (!inet_ntop(AF_INET6,
                           &reinterpret_cast<sockaddr_in6*>(&tmp)->sin6_addr,
                           ip, INET6_ADDRSTRLEN)) {
                ip[0] = '\0';
            }
            port = ntohs(reinterpret_cast<sockaddr_in6*>(&tmp)->sin6_port);
        }
        if (tmp.ss_family == AF_INET) {
            if (!inet_ntop(AF_INET,
                           &reinterpret_cast<sockaddr_in*>(&tmp)->sin_addr, ip,
                           INET_ADDRSTRLEN)) {
                ip[0] = '\0';
            }
            port = ntohs(reinterpret_cast<sockaddr_in*>(&tmp)->sin_port);
        }
        buffer[r] = '\0';
        std::cout << "[" << ip << ":" << port << "] " << buffer << std::endl;
    }
    close(fd);
    return 0;
}
