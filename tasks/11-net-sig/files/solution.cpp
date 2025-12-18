#include <cerrno>
#include <csignal>
#include <cstdint>
#include <exception>
#include <fcntl.h>
#include <iostream>
#include <signal.h>
#include <unistd.h>
#include <vector>

volatile sig_atomic_t current_fd = -1;
volatile sig_atomic_t is_term = false;

void HandleSignal(int signal) {
    if (signal == SIGTERM) {
        is_term = true;
        return;
    }
    current_fd = signal - SIGRTMIN;
}

int main(int argc, char* argv[]) {
    if (argc == 0) {
        return 0;
    }
    std::vector<int> fds(argc - 1);
    std::vector<bool> is_finished(argc - 1);
    std::vector<int64_t> results(argc - 1);
    for (int i = 0; i < argc - 1; ++i) {
        fds[i] = -1;
    }
    std::cout << getpid() << std::endl;
    sigset_t mask1;
    sigemptyset(&mask1);
    sigaddset(&mask1, SIGTERM);
    for (int i = 0; i < argc - 1; ++i) {
        sigaddset(&mask1, SIGRTMIN + i);
    }
    sigprocmask(SIG_BLOCK, &mask1, nullptr);

    struct sigaction sig_handler{};

    sig_handler.sa_handler = HandleSignal;
    sig_handler.sa_flags = 0;
    sigemptyset(&sig_handler.sa_mask);
    sig_handler.sa_flags = 0;
    sigemptyset(&sig_handler.sa_mask); 
    sigaction(SIGTERM, &sig_handler, 0);
    for (int i = 0; i < argc - 1; ++i) {
        sigaction(SIGRTMIN + i, &sig_handler, 0);
    }
    sigset_t lock_mask;
    sigemptyset(&lock_mask);
    while (!is_term) {
        ssize_t id = current_fd;
        if (id >= argc - 1 || id < 0 || is_finished[id]) {
            sigsuspend(&lock_mask);
            continue;
        }
        if (fds[id] == -1) {
            sigset_t tmp_mask;
            sigprocmask(SIG_SETMASK, &lock_mask, &tmp_mask);
            fds[id] = open(argv[id + 1], O_RDONLY);
            sigprocmask(SIG_SETMASK, &tmp_mask, nullptr);
            if (fds[id] < 0) {
                if (errno == EINTR) {
                    continue;
                }
                current_fd = -1;
                is_finished[id] = true;
                continue;
            }
        }
        char buffer[32];
        sigset_t tmp_mask;
        sigprocmask(SIG_SETMASK, &lock_mask, &tmp_mask);
        ssize_t r = read(fds[id], buffer, 16);
        sigprocmask(SIG_SETMASK, &tmp_mask, nullptr);
        if (r < 0) {
            if (errno == EINTR) {
                continue;
            }
            is_finished[id] = true;
            close(fds[id]);
            fds[id] = -1;
            current_fd = -1;
            continue;
        }
        if (r == 0) {
            is_finished[id] = true;
            close(fds[id]);
            fds[id] = -1;
            current_fd = -1;
            continue;
        }
        if (r == 16) {
            buffer[15] = '\0';
        } else {
            buffer[r] = '\0';
        }
        results[id] += strtoll(buffer, NULL, 10);
    }
    for (int i = 0; i < argc - 1; ++i) {
        if (!is_finished[i] && fds[i] >= 0) {
            close(fds[i]);
        }
        std::cout << results[i] << "\n";
    }
    return 0;
}
