#include <fcntl.h>
#include <sys/wait.h>
#include <unistd.h>

int main(int argc, char** argv) {
    if (argc < 4) {
        return -1;
    }
    auto cmd = argv[1];
    auto file1 = argv[2];
    auto file2 = argv[3];
    auto pid = fork();
    if (pid < 0) {
        return -1;
    } else if (pid) {
        int wstatus;
        waitpid(pid, &wstatus, 0);
    } else {
        int fd_file1 = open(file1, O_RDONLY);
        if (fd_file1 < 0) {
            return -1;
        }
        int fd_file2 = open(file2, O_RDWR | O_CREAT | O_TRUNC, 0666);
        if (fd_file2 < 0) {
            return -1;
        }
        if (dup2(fd_file1, STDIN_FILENO) < 0) {
            close(fd_file1);
            close(fd_file2);
            _exit(-1);
        }
        if (dup2(fd_file2, STDOUT_FILENO) < 0) {
            close(fd_file1);
            close(fd_file1);
            _exit(-1);
        }
        close(fd_file1);
        close(fd_file2);
        execlp(cmd, cmd, NULL);
    }
    return 0;
}
