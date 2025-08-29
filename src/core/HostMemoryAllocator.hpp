#pragma once

#include "common.hpp"

namespace core {

class HostMemoryAllocator {
    std::unordered_map<void*, size_t> allocation_table_;

    HostMemoryAllocator() noexcept {
        std::cerr << std::format("host memory allocator has been initialized.") << std::endl;
    }

public:
    ~HostMemoryAllocator() noexcept {
        std::cerr << std::format("host memory allocator has been finalized.") << std::endl;
    }
    HostMemoryAllocator(const HostMemoryAllocator&) = delete;
    auto& operator=(const HostMemoryAllocator&) = delete;
    HostMemoryAllocator(HostMemoryAllocator&&) = delete;
    auto& operator=(HostMemoryAllocator&&) = delete;

    static auto& get() noexcept {
        static auto allocator = HostMemoryAllocator();
        return allocator;
    }

    void* allocation(size_t size, size_t alignment) {
        auto p = _aligned_malloc(size, alignment);
        std::cerr << std::format("{} bytes allocated in {}", size, p) << std::endl;
        if(p) {
            allocation_table_[p] = size;
        }
        return p;
    }

    void* reallocation(void* original, size_t size, size_t alignment) {
        auto p = _aligned_realloc(original, size, alignment);
        std::cerr << std::format("{} bytes reallocated from {} to {}", size, original, p) << std::endl;
        if(p) {
            allocation_table_.erase(original);
            allocation_table_[p] = size;
        }
        return p;
    }

    void deallocation(void* memory) {
        std::cerr << std::format("address {} is freed", memory) << std::endl;
        if(allocation_table_.find(memory) != allocation_table_.end()) {
            allocation_table_.erase(memory);
        }
        _aligned_free(memory);
    }
};

template<typename T>
class STLAllocatorInterface {
public:
    using value_type = T;

    STLAllocatorInterface() noexcept {}
    template<typename U>
    STLAllocatorInterface(const STLAllocatorInterface<U>&) noexcept {}

    T* allocate(size_t n) {
        return reinterpret_cast<T*>(HostMemoryAllocator::get().allocation(sizeof(T) * n, alignof(T)));
    }

    void deallocate(T* p, size_t) {
        HostMemoryAllocator::get().deallocation(p);
    }
};

template<typename T, typename U>
bool operator==(const STLAllocatorInterface<T>&, const STLAllocatorInterface<U>&) {
    return true;
}

template<typename T, typename U>
bool operator!=(const STLAllocatorInterface<T>&, const STLAllocatorInterface<U>&) {
    return false;
}

}