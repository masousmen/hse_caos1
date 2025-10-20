#include <cstdio>
#include <cstdlib>
#include <fcntl.h>
#include <iostream>
#include <string>
#include <sys/wait.h>
#include <unistd.h>

ssize_t WriteAll(int fd, char* buffer, size_t size) {
    size_t written = 0;
    while (written < size) {
        ssize_t w = write(fd, buffer, size);
        if (w < 0) {
            return -errno;
        }
        buffer += w;
        written += w;
    }
    return written;
}

int main(int argc, char** argv) {
    if (argc < 2) {
        return -1;
    }
    auto code = argv[1];
    std::string path = "/tmp.c";
    int tmp_file = open(path.data(), O_WRONLY | O_CREAT | O_TRUNC, 0666);
    if (tmp_file < 0) {
        return -errno;
    }
    std::string file_code = "void tmp_checker() {\n";
    file_code += code;
    file_code += "\n}\n";
    ssize_t w = WriteAll(tmp_file, file_code.data(), file_code.size());
    close(tmp_file);
    if (w < 0) {
        return -errno;
    }
    int pid = fork();
    if (pid < 0) {
        return -1;
    }

    if (pid == 0) {
        execlp("gcc", "gcc", "-fsyntax-only", path.data(), NULL);
        _exit(1);
    }
    int wstatus;
    waitpid(pid, &wstatus, 0);
    if (remove(path.data()) < 0) {
        return -1;
    }
    if (WIFEXITED(wstatus) && WEXITSTATUS(wstatus) == 0) {
        std::cout << "Valid\n";
        return 0;
    }
    std::cout << "Invalid\n";
    return 0;
}
