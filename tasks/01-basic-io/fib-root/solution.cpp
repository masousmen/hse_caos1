#include <cstdint>  // int64_t
#include <limits>
#include <unistd.h>  // read/write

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

void find_root(int64_t current) {
    char output[64];
    size_t len = 0;
    int64_t fib0 = 1;
    int64_t fib1 = 1;
    size_t idx = 0;
    while (fib1 <= current &&
           std::numeric_limits<int64_t>::max() - fib1 >= fib0) {
        int64_t tmp = fib1;
        fib1 += fib0;
        fib0 = tmp;
        idx++;
    }
    if (fib1 <= current) {
        ++idx;
    }
    while (idx > 0) {
        if ((idx % 16) < 10) {
            output[len++] = '0' + (idx % 16);
        } else {
            output[len++] = 'a' + ((idx % 16) - 10);
        }
        idx /= 16;
    }
    for (size_t i = 0; i < len / 2; ++i) {
        char tmp = output[i];
        output[i] = output[len - 1 - i];
        output[len - 1 - i] = tmp;
    }
    output[len++] = '\n';
    write_all(1, output, len);
}

int main() {
    char buf[64];
    ssize_t r;
    int64_t current = 0;
    bool is_end = false;
    while ((r = read(0, buf, sizeof(buf))) > 0) {
        for (int i = 0; i < r; ++i) {
            if (!(('0' <= buf[i] && '9' >= buf[i]) ||
                  ('a' <= buf[i] && buf[i] <= 'f'))) {
                find_root(current);
                current = 0;
                is_end = true;
            } else {
                current *= 16;
                if (('0' <= buf[i] && '9' >= buf[i])) {
                    current += (buf[i] - '0');
                } else {
                    current += (buf[i] - 'a') + 10;
                }
                is_end = false;
            }
        }
    }
    if (!is_end) {
        find_root(current);
    }
}
