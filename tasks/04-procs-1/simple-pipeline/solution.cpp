#include <sys/wait.h>
#include <unistd.h>

int main(int argc, char* argv[]) {
    if (argc < 3) {
        return -1;
    }
    auto cmd1 = argv[1];
    auto cmd2 = argv[2];
    int fd[2];
    if (pipe(fd) < 0) {
        return -1;
    }
    int pid1 = fork();
    if (pid1 < 0) {
        return -1;
    } else if (pid1 == 0) {
        dup2(fd[1], STDOUT_FILENO);
        close(fd[0]);
        close(fd[1]);
        execlp(cmd1, cmd1, NULL);
        _exit(-1);
    }
    int pid2 = fork();
    if (pid2 < 0) {
        return -1;
    } else if (pid2 == 0) {
        dup2(fd[0], STDIN_FILENO);
        close(fd[0]);
        close(fd[1]);
        execlp(cmd2, cmd2, NULL);
        _exit(-1);
    }
    int wstatus;
    close(fd[0]);
    close(fd[1]);
    waitpid(pid1, &wstatus, 0);
    waitpid(pid2, &wstatus, 0);
    return 0;
}
