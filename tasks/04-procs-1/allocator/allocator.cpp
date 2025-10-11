#include "allocator.hpp"

#include <sys/mman.h>
#include <syscalls.hpp>

#include <type_traits>

static constexpr size_t kPageSize = 1 << 12;

template <const size_t kBlockSize>
struct SmallAllocator {

    void* Allocate() {
        if (first_block != nullptr) {
            void* result = first_block;
            first_block = *static_cast<void**>(first_block);
            return result;
        }

        void* raw_data =
            MMap(nullptr, (kBlockSize + kPageSize - 1) / kPageSize * kPageSize,
                 PROT_READ | PROT_WRITE, MAP_ANONYMOUS | MAP_PRIVATE, -1, 0);
        if (raw_data == MAP_FAILED) {
            return nullptr;
        }
        for (size_t i = 0; i < kPageSize / kBlockSize; ++i) {
            void* new_block = static_cast<char*>(raw_data) + i * kBlockSize;
            *static_cast<void**>(new_block) = first_block;
            first_block = new_block;
        }
        void* result = first_block;
        first_block = *static_cast<void**>(first_block);
        return result;
    }

    void Deallocate(void* ptr) {
        *static_cast<void**>(ptr) = first_block;
        first_block = ptr;
    }

    void* first_block;
};

struct AllocatorState {
    static constexpr size_t kReservedSize = 16;

    void* Allocate(size_t size) {
        size += kReservedSize;
        size_t rsize = GetSize(size);
        void* new_block = nullptr;
        if (rsize <= 32) {
            new_block = allocator32.Allocate();
        } else if (rsize <= 64) {
            new_block = allocator64.Allocate();
        } else if (rsize <= 128) {
            new_block = allocator128.Allocate();
        } else if (rsize <= 256) {
            new_block = allocator256.Allocate();
        } else if (rsize <= 512) {
            new_block = allocator512.Allocate();
        } else if (rsize <= 1024) {
            new_block = allocator1024.Allocate();
        } else if (rsize <= 2048) {
            new_block = allocator2048.Allocate();
        } else {
            size_t pages = (size + kReservedSize + kPageSize - 1) / kPageSize;
            new_block = MMap(nullptr, pages * kPageSize, PROT_READ | PROT_WRITE,
                             MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
            if (new_block == MAP_FAILED) {
                return nullptr;
            }
        }
        *static_cast<size_t*>(new_block) = size;
        return static_cast<char*>(new_block) + kReservedSize;
    }

    void Deallocate(void* ptr) {
        void* block = static_cast<char*>(ptr) - kReservedSize;
        size_t size = *static_cast<size_t*>(block);
        size_t rsize = GetSize(size);
        if (rsize <= 32) {
            allocator32.Deallocate(block);
        } else if (rsize <= 64) {
            allocator64.Deallocate(block);
        } else if (rsize <= 128) {
            allocator128.Deallocate(block);
        } else if (rsize <= 256) {
            allocator256.Deallocate(block);
        } else if (rsize <= 512) {
            allocator512.Deallocate(block);
        } else if (rsize <= 1024) {
            allocator1024.Deallocate(block);
        } else if (rsize <= 2048) {
            allocator2048.Deallocate(block);
        } else {
            size_t pages = (size + kReservedSize + kPageSize - 1) / kPageSize;
            MUnMap(block, pages * kPageSize);
        }
    }

    size_t GetSize(size_t x) const {
        size_t s = 1;
        while (s <= x) {
            s <<= 1;
        }
        return s;
    }

    SmallAllocator<32> allocator32;
    SmallAllocator<64> allocator64;
    SmallAllocator<128> allocator128;
    SmallAllocator<256> allocator256;
    SmallAllocator<512> allocator512;
    SmallAllocator<1024> allocator1024;
    SmallAllocator<2048> allocator2048;
};

static_assert(std::is_trivially_constructible_v<AllocatorState>);
static AllocatorState allocator;

void* Allocate(size_t size) {
    return allocator.Allocate(size);
}

void Deallocate(void* ptr) {
    allocator.Deallocate(ptr);
}
