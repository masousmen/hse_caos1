#include <cstdlib>
#include <signal.h>
#include <sys/wait.h>
#include <unistd.h>

int main(int argc, char* argv[]) {
    if (argc < 3) {
        return 125;
    }

    auto cmd = argv[2];
    int pid1 = fork();
    if (pid1 == 0) {
        execlp("sleep", "sleep", argv[1], NULL);
        _exit(125);
    }
    int pid2 = fork();
    if (pid2 == 0) {
        execvp(cmd, argv + 2);
        _exit(125);
    }
    int wstatus1, wstatus2;
    int first_pid = waitpid(-1, &wstatus1, 0);
    if (first_pid == pid1) {
        kill(pid2, SIGTERM);
        waitpid(pid2, &wstatus2, 0);
        if (WIFEXITED(wstatus1) && WEXITSTATUS(wstatus1) == 0) {
            if (WIFEXITED(wstatus2) == 0) {
                return 124;
            } else {
                return 125;
            }
        }
        return 125;
    } else if (first_pid == pid2) {
        kill(pid1, SIGTERM);
        waitpid(pid1, &wstatus2, 0);
        if (WIFEXITED(wstatus1)) {
            if (WEXITSTATUS(wstatus1) == 0) {
                return 0;
            }
            return WEXITSTATUS(wstatus1);
        }
        return 125;
    }
}
