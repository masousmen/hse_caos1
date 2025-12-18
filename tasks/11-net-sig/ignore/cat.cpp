#include <csignal>
#include <signal.h>
#include <unistd.h>

extern void IgnoreSignal(int) {
    static const char ignore_msg[] = "We communicate on my terms.\n";
    ssize_t written = 0;
    while (written < static_cast<ssize_t>(sizeof(ignore_msg) - 1)) {
        ssize_t w = write(STDOUT_FILENO, ignore_msg + written,
                          sizeof(ignore_msg) - 1 - written);
        written += w;
    }
}

int main() {
    struct sigaction signal_handler;
    signal_handler.sa_handler = IgnoreSignal;
    char buffer[1024];
    sigaction(SIGTERM, &signal_handler, nullptr);
    ssize_t r;
    while ((r = read(STDIN_FILENO, buffer, 1024)) > 0) {
        ssize_t written = 0;
        while (written < r) {
            ssize_t w = write(STDOUT_FILENO, buffer + written, r - written);
            written += w;
        }
    }
    return 0;
}
