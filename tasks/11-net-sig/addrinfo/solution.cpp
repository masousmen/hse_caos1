
#include <arpa/inet.h>
#include <iostream>
#include <netdb.h>
#include <netinet/in.h>
#include <string>
#include <sys/socket.h>
#include <sys/types.h>

int main() {
    std::string hostname;
    std::string servname;
    while (std::cin >> hostname) {
        std::cin >> servname;
        addrinfo hints{};
        addrinfo* info;
        hints.ai_family = AF_INET;
        int addrinf =
            getaddrinfo(hostname.c_str(), servname.c_str(), &hints, &info);
        if (addrinf < 0) {
            std::cout << gai_strerror(addrinf) << "\n";
            continue;
        }
        bool flag = false;
        sockaddr_in* result;
        auto current_adr = info;
        uint32_t min_adr;
        while (current_adr != nullptr) {
            sockaddr_in* tmp =
                reinterpret_cast<sockaddr_in*>(current_adr->ai_addr);
            if (!flag || ntohl(tmp->sin_addr.s_addr) < min_adr) {
                flag = true;
                result = tmp;
                min_adr = ntohl(tmp->sin_addr.s_addr);
            }
            current_adr = current_adr->ai_next;
        }
        if (flag) {
            std::cout << inet_ntoa(result->sin_addr) << ":"
                      << ntohs(result->sin_port) << "\n";
        }
        freeaddrinfo(info);
    }
    return 0;
}
