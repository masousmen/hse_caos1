#include <cerrno>
#include <fcntl.h>
#include <iostream>
#include <sys/mman.h>
#include <sys/stat.h>

using DataType = double;

int main(int argc, char* argv[]) {
    if (argc < 2) {
        return -1;
    }
    int fd = open(argv[1], O_RDONLY);
    if (fd < 0) {
        return -1;
    }
    struct stat info;
    if (fstat(fd, &info) == -1) {
        return -1;
    }
    size_t size = info.st_size;
    void* data = mmap(NULL, size, PROT_READ, MAP_PRIVATE, fd, 0);
    DataType* numbers = static_cast<DataType*>(data);
    DataType result = 0;
    for (size_t i = 0; i < size / sizeof(DataType); ++i) {
        result += numbers[i];
    }
    result /= (static_cast<DataType>(size) / sizeof(DataType));
    std::cout << std::hexfloat << result << "\n";
    return 0;
}
