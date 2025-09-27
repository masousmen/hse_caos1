#include <iostream>

#include <sys/stat.h>
#include <sys/types.h>
#include <unistd.h>

int main(int argc, const char* argv[]) {
    for (int i = 1; i < argc; ++i) {
        auto path = argv[i];
        struct stat info;
        if (lstat(path, &info)) {
            std::cout << path << " (missing)\n";
            continue;
        }
        if (S_ISLNK(info.st_mode)) {
            if (stat(path, &info)) {
                std::cout << path << " (broken symlink)\n";
                continue;
            }
        }
        std::cout << path << "\n";
    }
}
