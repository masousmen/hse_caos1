#pragma once

#include <atomic>
#include <climits>
#include <cstdint>
#include <linux/futex.h>
#include <sys/syscall.h>
#include <unistd.h>

class RWLock {
  public:
    RWLock() : state_(0) {
    }

    RWLock(const RWLock&) = delete;
    RWLock& operator=(const RWLock&) = delete;

    RWLock(RWLock&&) = delete;
    RWLock& operator=(RWLock&&) = delete;

    void ReadLock() {
        while (true) {
            uint32_t current = state_.load();
            if (current & (1 | (((1 << 9) - 1) << 1))) {
                syscall(SYS_futex, &state_, FUTEX_WAIT_PRIVATE, current,
                        nullptr, nullptr, 0);
                continue;
            }
            if (state_.compare_exchange_weak(current, current + (1 << 10))) {
                return;
            }
        }
    }

    void WriteLock() {
        state_.fetch_add((1 << 1));
        while (true) {
            uint32_t current = state_.load();
            if (((current & (((1 << 10) - 1) << 10)) != 0) || (current & 1)) {
                syscall(SYS_futex, &state_, FUTEX_WAIT_PRIVATE, current,
                        nullptr, nullptr, 0);
                continue;
            }
            if (state_.compare_exchange_weak(current,
                                             (current - (1 << 1)) | 1)) {
                return;
            }
        }
    }

    bool ReadTryLock() {
        uint32_t current = state_.load();
        if (current & (1 | (((1 << 9) - 1) << 1))) {
            return false;
        }
        while (!state_.compare_exchange_weak(current, current + (1 << 10))) {
            if (current & (1 | (((1 << 9) - 1) << 1))) {
                return false;
            }
        }
        return true;
    }

    bool WriteTryLock() {
        uint32_t current = state_.load();
        if ((current & (((1 << 10) - 1) << 10)) || (current & 1)) {
            return false;
        }
        return state_.compare_exchange_strong(current, current | 1);
    }

    void WriteUnlock() {
        state_.fetch_and(~static_cast<uint32_t>(1));
        syscall(SYS_futex, &state_, FUTEX_WAKE_PRIVATE, INT_MAX, nullptr,
                nullptr, 0);
    }

    void ReadUnlock() {
        uint32_t old_state = state_.fetch_sub((1 << 10));
        if ((old_state & (((1 << 10) - 1) << 10)) == (1 << 10) &&
            old_state & (((1 << 9) - 1) << 1)) {
            syscall(SYS_futex, &state_, FUTEX_WAKE_PRIVATE, INT_MAX, nullptr,
                    nullptr, 0);
        }
    }

  private:
    std::atomic<uint32_t> state_;
};
