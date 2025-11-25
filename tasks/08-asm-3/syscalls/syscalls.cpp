#include "syscalls.hpp"

#include <cstdint>
#include <fcntl.h>
#include <sys/mman.h>
#include <sys/syscall.h>
#include <unistd.h>

int64_t Syscall(int64_t call_number, int64_t arg1 = 0, int64_t arg2 = 0,
                   int64_t arg3 = 0, int64_t arg4 = 0, int64_t arg5 = 0,
                   int64_t arg6 = 0) {
    register int64_t rax asm("rax") = call_number;
    register int64_t rdi asm("rdi") = arg1;
    register int64_t rsi asm("rsi") = arg2;
    register int64_t rdx asm("rdx") = arg3;
    register int64_t r8 asm("r8") = arg5;
    register int64_t r9 asm("r9") = arg6;
    register int64_t r10 asm("r10") = arg4;
    asm("syscall"
        : "+r"(rax)
        : "r"(rdi), "r"(rsi), "r"(rdx), "r"(r8), "r"(r9), "r"(r10)
        : "rcx", "r11", "memory");

    return rax;
}

int Pipe2(int* pipes, int flags) {
    return Syscall(SYS_pipe2, reinterpret_cast<int64_t>(pipes),
                      static_cast<int64_t>(flags), 0, 0, 0, 0);
}

int Open(const char* filename, int flags, mode_t mode) {
    return Syscall(SYS_openat, AT_FDCWD, reinterpret_cast<int64_t>(filename),
                      static_cast<int64_t>(flags), static_cast<int64_t>(mode),
                      0, 0);
}

int Close(int fd) {
    return Syscall(SYS_close, static_cast<int64_t>(fd), 0, 0, 0, 0, 0);
}

ssize_t Write(int fd, const char* buf, size_t count) {
    return Syscall(SYS_write, static_cast<int64_t>(fd),
                      reinterpret_cast<int64_t>(buf),
                      static_cast<int64_t>(count), 0, 0, 0);
}

ssize_t Read(int fd, char* buf, size_t count) {
    return Syscall(SYS_read, static_cast<int64_t>(fd),
                      reinterpret_cast<int64_t>(buf),
                      static_cast<int64_t>(count), 0, 0, 0);
}

void* MMap(void* mem, size_t len, int prot, int flags, int fd, off_t offset) {
    return reinterpret_cast<void*>(Syscall(
        SYS_mmap, reinterpret_cast<int64_t>(mem), static_cast<int64_t>(len),
        static_cast<int64_t>(prot), static_cast<int64_t>(flags),
        static_cast<int64_t>(fd), reinterpret_cast<int64_t>(offset)));
}

int MUnMap(void* addr, size_t len) {
    return Syscall(SYS_munmap, reinterpret_cast<int64_t>(addr),
                      static_cast<int64_t>(len), 0, 0, 0, 0);
}
