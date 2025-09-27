#include <cerrno>
#include <string>
#include <string_view>
#include <sys/types.h>
#include <unistd.h>
#include <utility>
#include <variant>

template <class F>
std::variant<std::pair<std::string, std::string>, int>
CaptureOutput(F&& f, std::string_view input) {
    int old_stdin = dup(0);
    int old_stdout = dup(1);
    int old_stderr = dup(2);
    if (old_stdin == -1 || old_stdout == -1 || old_stderr == -1) {
        int err = errno;
        if (old_stdin != -1) {
            close(old_stdin);
        }
        if (old_stdout != -1) {
            close(old_stdout);
        }
        if (old_stderr != -1) {
            close(old_stderr);
        }
        return err;
    }
    int pipe_stdin[2];
    int pipe_stdout[2];
    int pipe_stderr[2];
    if (pipe(pipe_stdin) == -1) {
        int err = errno;
        close(old_stdin);
        close(old_stdout);
        close(old_stderr);
        return err;
    }
    if (pipe(pipe_stdout) == -1) {
        int err = errno;
        close(old_stdin);
        close(old_stdout);
        close(old_stderr);
        close(pipe_stdin[0]);
        close(pipe_stdin[1]);
        return err;
    }
    if (pipe(pipe_stderr) == -1) {
        int err = errno;
        close(old_stdin);
        close(old_stdout);
        close(old_stderr);
        close(pipe_stdin[0]);
        close(pipe_stdin[1]);
        close(pipe_stdout[0]);
        close(pipe_stdout[1]);
        return err;
    }
    if (dup2(pipe_stdin[0], 0) == -1) {
        int err = errno;
        close(old_stdin);
        close(old_stdout);
        close(old_stderr);
        close(pipe_stdin[0]);
        close(pipe_stdin[1]);
        close(pipe_stdout[0]);
        close(pipe_stdout[1]);
        close(pipe_stderr[0]);
        close(pipe_stderr[1]);
        return err;
    }
    if (dup2(pipe_stdout[1], 1) == -1) {
        int err = errno;
        dup2(old_stdin, 0);
        close(old_stdin);
        close(old_stdout);
        close(old_stderr);
        close(pipe_stdin[0]);
        close(pipe_stdin[1]);
        close(pipe_stdout[0]);
        close(pipe_stdout[1]);
        close(pipe_stderr[0]);
        close(pipe_stderr[1]);
        return err;
    }
    if (dup2(pipe_stderr[1], 2) == -1) {
        int err = errno;
        dup2(old_stdin, 0);
        dup2(old_stdout, 1);
        close(old_stdin);
        close(old_stdout);
        close(old_stderr);
        close(pipe_stdin[0]);
        close(pipe_stdin[1]);
        close(pipe_stdout[0]);
        close(pipe_stdout[1]);
        close(pipe_stderr[0]);
        close(pipe_stderr[1]);
        return err;
    }
    close(pipe_stdin[0]);
    close(pipe_stdout[1]);
    close(pipe_stderr[1]);
    ssize_t w = 0;
    const char* data = input.data();
    size_t remaining = input.size();
    while (remaining > 0) {
        w = write(pipe_stdin[1], data, remaining);
        if (w < 0) {
            int err = errno;
            dup2(old_stdin, 0);
            dup2(old_stdout, 1);
            dup2(old_stderr, 2);
            close(old_stdin);
            close(old_stdout);
            close(old_stderr);
            close(pipe_stdin[1]);
            close(pipe_stdout[0]);
            close(pipe_stderr[0]);
            return err;
        }
        data += w;
        remaining -= w;
    }
    close(pipe_stdin[1]);
    f();
    std::pair<std::string, std::string> result;
    char buffer[4096];
    ssize_t r;
    dup2(old_stdin, 0);
    dup2(old_stdout, 1);
    dup2(old_stderr, 2);
    close(old_stdin);
    close(old_stdout);
    close(old_stderr);
    while ((r = read(pipe_stdout[0], buffer, sizeof(buffer))) > 0) {
        result.first.append(buffer, r);
    }
    while ((r = read(pipe_stderr[0], buffer, sizeof(buffer))) > 0) {
        result.second.append(buffer, r);
    }
    close(pipe_stdout[0]);
    close(pipe_stderr[0]);
    return result;
}