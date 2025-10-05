#include "simple-allocator.hpp"

#include <sys/mman.h>
#include <syscalls.hpp>

#include <cstddef>
#include <type_traits>

struct AllocatorState {
    static constexpr size_t kBlockSize = 16;
    static constexpr size_t kPageSize = 1 << 12;

    void* Allocate16() {
        if (first_block != nullptr) {
            void* result = first_block;
            first_block = *static_cast<void**>(first_block);
            return result;
        }
        void* raw_data = MMap(nullptr, kPageSize, PROT_READ | PROT_WRITE,
                              MAP_ANONYMOUS | MAP_PRIVATE, -1, 0);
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

static AllocatorState allocator_state_;
static_assert(std::is_trivially_constructible_v<AllocatorState>);

void* Allocate16() {
    return allocator_state_.Allocate16();
}

void Deallocate16(void* ptr) {
    allocator_state_.Deallocate(ptr);
}
