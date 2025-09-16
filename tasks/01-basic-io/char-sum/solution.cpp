#include <cctype>  // std::isdigit
#include <unistd.h>

bool write_all(int fd, const char* buf, size_t count) {
    size_t written = 0;
    while (written < count) {
        ssize_t w = write(fd, buf, count - written);
        if (w == -1) {
            return false;
        }
        written += w;
        buf += w;
    }
    return true;
}

int main() {
    int sum = 0;
    char buf[16];
    ssize_t r;
    while ((r = read(0, buf, sizeof(buf))) > 0) {
        for (int i = 0; i < r; ++i) {
            if (std::isdigit(buf[i])) {
                sum += buf[i] - '0';
            }
        }
    }
    char output[32];
    int len = 0;
    if (sum == 0) {
        output[len++] = '0';
    } else {
        while (sum > 0) {
            output[len++] = '0' + (sum % 10);
            sum /= 10;
        }
        for (int i = 0; i < len / 2; ++i) {
            char tmp = output[i];
            output[i] = output[len - 1 - i];
            output[len - 1 - i] = tmp;
        }
    }
    output[len++] = '\n';
    write_all(1, output, len);
    return 0;
}
