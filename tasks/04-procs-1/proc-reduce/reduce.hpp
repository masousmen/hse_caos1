#pragma once

#include <cstdint>
#include <sys/wait.h>
#include <unistd.h>
#include <unused.hpp>  // TODO: remove before flight.
#include <vector>

template <class F>
uint64_t Reduce(uint64_t from, uint64_t to, uint64_t init, F&& f,
                size_t max_parallelism) {
    const uint64_t step = (to - from) / max_parallelism;
    std::vector<int> fds_in(max_parallelism * 2);
    std::vector<int> pids(max_parallelism);
    for (size_t proc_id = 0; proc_id < max_parallelism; ++proc_id) {
        int new_fd[2];
        if (pipe(new_fd) < 0) {
            return 0;
        }
        fds_in[proc_id * 2] = new_fd[0];
        int new_pid = fork();
        if (new_pid < 0) {
            uint64_t tmp = proc_id * step + from;
            for (uint64_t elem = proc_id * step + from + 1;
                 elem < proc_id * (step + 1) && elem < to; ++elem) {
                tmp = f(tmp, elem);
            }
            if (write(new_fd[1], &tmp, sizeof(tmp)) < 0) {
                return 0;
            }
        } else if (new_pid == 0) {
            close(new_fd[0]);
            uint64_t tmp = proc_id * step + from;
            for (uint64_t elem = proc_id * step + from + 1;
                 elem < proc_id * (step + 1) && elem < to; ++elem) {
                tmp = f(tmp, elem);
            }
            if (write(new_fd[1], &tmp, sizeof(tmp)) < 0) {
                _exit(1);
            }
            close(new_fd[1]);
            _exit(0);
        } else {
            pids[proc_id] = new_pid;
        }
        close(new_fd[1]);
    }
    for (const auto& pid : pids) {
        int wstatus;
        waitpid(pid, &wstatus, 0);
    }
    uint64_t result = init;
    for (size_t proc_id = 0; proc_id < max_parallelism; ++proc_id) {
        uint64_t tmp;
        if (read(fds_in[proc_id * 2], &tmp, sizeof(tmp)) < 0) {
            return 0;
        }
        result = f(result, tmp);
        close(fds_in[proc_id * 2]);
    }
    return result;
}
