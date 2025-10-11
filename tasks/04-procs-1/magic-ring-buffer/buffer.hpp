#pragma once

#include <cerrno>
#include <cstddef>
#include <cstdint>
#include <fcntl.h>
#include <span>
#include <sys/mman.h>
#include <variant>

struct RingBuffer {
    using ElementType = int64_t;
    static constexpr size_t kPageSize = 1 << 12;

    RingBuffer()
        : buffer_(nullptr), head_(0), tail_(0), capacity_(0), size_(0) {
    }

    RingBuffer(const RingBuffer&) = delete;
    RingBuffer& operator=(const RingBuffer&) = delete;

    RingBuffer(RingBuffer&& other)
        : buffer_(other.buffer_), head_(other.head_), tail_(other.tail_),
          capacity_(other.capacity_), size_(other.size_) {
        other.buffer_ = nullptr;
        other.head_ = 0;
        other.tail_ = 0;
        other.capacity_ = 0;
        other.size_ = 0;
    }

    RingBuffer& operator=(RingBuffer&& other) {
        if (this != &other) {
            if (capacity_ > 0) {
                size_t buffer_size =
                    (capacity_ * sizeof(ElementType) + kPageSize - 1) /
                    kPageSize * kPageSize;
                munmap(buffer_, buffer_size * 2);
                capacity_ = 0;
            }
            buffer_ = other.buffer_;
            head_ = other.head_;
            tail_ = other.tail_;
            capacity_ = other.capacity_;
            size_ = other.size_;
            other.buffer_ = nullptr;
            other.head_ = 0;
            other.tail_ = 0;
            other.capacity_ = 0;
            other.size_ = 0;
        }
        return *this;
    }

    ~RingBuffer() {
        if (capacity_ > 0) {
            size_t buffer_bytes =
                (capacity_ * sizeof(ElementType) + kPageSize - 1) / kPageSize *
                kPageSize;
            munmap(buffer_, buffer_bytes * 2);
            buffer_ = nullptr;
            capacity_ = 0;
        }
    }

    static std::variant<RingBuffer, int> Create(size_t capacity) {
        RingBuffer result;
        result.head_ = 0;
        result.tail_ = 0;
        result.size_ = 0;
        size_t buffer_size =
            ((capacity * sizeof(ElementType) + kPageSize - 1) / kPageSize) *
            kPageSize;
        void* reserve = mmap(nullptr, buffer_size * 2, PROT_NONE,
                             MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
        if (reserve == MAP_FAILED) {
            return errno;
        }
        void* buffer = mmap(reserve, buffer_size, PROT_READ | PROT_WRITE,
                            MAP_SHARED | MAP_ANONYMOUS | MAP_FIXED, -1, 0);
        if (buffer == MAP_FAILED) {
            munmap(reserve, buffer_size * 2);
            return errno;
        }
        if (mremap(buffer, buffer_size, buffer_size,
                   MREMAP_MAYMOVE | MREMAP_FIXED | MREMAP_DONTUNMAP,
                   static_cast<char*>(buffer) + buffer_size) == MAP_FAILED) {
            munmap(buffer, buffer_size);
            munmap(reserve, buffer_size * 2);
            return errno;
        }
        result.capacity_ = buffer_size / sizeof(ElementType);
        result.buffer_ = static_cast<ElementType*>(buffer);
        return result;
    }

    size_t Capacity() const {
        return capacity_;
    }

    void PushBack(ElementType value) {
        buffer_[tail_] = value;
        tail_ = (tail_ + 1) % capacity_;
        ++size_;
    }

    void PopBack() {
        tail_ = (tail_ - 1 + capacity_) % capacity_;
        --size_;
    }

    void PushFront(ElementType value) {
        head_ = (head_ - 1 + capacity_) % capacity_;
        buffer_[head_] = value;
        ++size_;
    }

    void PopFront() {
        head_ = (head_ + 1) % capacity_;
        --size_;
    }

    std::span<ElementType> Data() {
        return std::span<ElementType>(buffer_ + head_, size_);
    }

  private:
    ElementType* buffer_;
    size_t head_;
    size_t tail_;
    size_t capacity_;
    size_t size_;
};