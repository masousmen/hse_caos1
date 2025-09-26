#pragma once

#include <errno.h>
#include <string_view>
#include <unistd.h>

struct BufWriter {
    BufWriter(int fd, size_t buf_capacity)
        : fd_(fd), buf_size_(0), buf_capacity_(buf_capacity) {
        buffer_ = new char[buf_capacity];
    }

    // Non-copyable
    BufWriter(const BufWriter&) = delete;
    BufWriter& operator=(const BufWriter&) = delete;

    // Non-movable
    BufWriter(BufWriter&&) = delete;
    BufWriter& operator=(BufWriter&&) = delete;

    int Write(std::string_view data) {
        size_t written = 0;
        while (written < data.size()) {
            if (buf_size_ == buf_capacity_) {
                int fl = Flush();
                if (fl < 0) {
                    return -errno;
                }
            }
            size_t used_chars =
                std::min(buf_capacity_ - buf_size_, data.size() - written);
            for (size_t i = 0; i < used_chars; ++i) {
                buffer_[i + buf_size_] = data[i + written];
            }
            buf_size_ += used_chars;
            written += used_chars;
        }
        return 0;
    }

    int Flush() {
        ssize_t wr = WriteAll(fd_, buffer_, buf_size_);
        if (wr < 0) {
            return -errno;
        }
        buf_size_ = 0;
        return 0;
    }

    ~BufWriter() {
        Flush();
        delete[] buffer_;
    }

  private:
    int fd_;
    size_t buf_size_;
    size_t buf_capacity_;
    char* buffer_;

    int WriteAll(int fd, const char* buf, size_t count) {
        size_t written = 0;
        while (written < count) {
            ssize_t w = write(fd, buf, count - written);
            if (w < 0) {
                return -errno;
            }
            written += w;
            buf += w;
        }
        return 0;
    }
};
