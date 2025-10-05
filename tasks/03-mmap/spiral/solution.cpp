#include <cstdint>
#include <cstdlib>
#include <fcntl.h>
#include <sys/mman.h>
#include <unistd.h>

using DataType = int32_t;

int main(int argc, char* argv[]) {
    if (argc < 4) {
        return -1;
    }
    auto path = argv[1];
    int fd = open(path, O_RDWR | O_CREAT | O_TRUNC, 0666);
    if (fd < 0) {
        return -1;
    }
    size_t rows = atoi(argv[2]);
    size_t cols = atoi(argv[3]);
    if (ftruncate(fd, rows * cols * sizeof(int32_t)) < 0) {
        return -1;
    }
    void* raw_data = mmap(nullptr, rows * cols * sizeof(int32_t),
                          PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0);
    DataType* data = static_cast<DataType*>(raw_data);
    size_t current = 0;
    ssize_t left = 0;
    ssize_t right = cols;
    ssize_t low = 0;
    ssize_t high = rows;
    while (current < rows * cols) {
        for (ssize_t i = left; i < right; ++i) {
            data[low * cols + i] = ++current;
        }
        ++low;
        if (current >= rows * cols) {
            break;
        }
        for (ssize_t i = low; i < high; ++i) {
            data[i * cols + right - 1] = ++current;
        }
        --right;
        if (current >= rows * cols) {
            break;
        }
        for (ssize_t i = right - 1; i >= left; --i) {
            data[cols * (high - 1) + i] = ++current;
        }
        --high;
        if (current >= rows * cols) {
            break;
        }
        for (ssize_t i = high - 1; i >= low; --i) {
            data[cols * i + left] = ++current;
        }
        ++left;
    }
    close(fd);
}
