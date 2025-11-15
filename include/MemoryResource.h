#pragma once
#include <iostream>
#include <memory_resource>
#include <vector>
#include <list>


class CustomMemoryResource : public std::pmr::memory_resource {
    private:
        // укзаатель на память и размер блока
        std::list<std::pair<void*, size_t>> allocations_;
        std::list<std::pair<void*, size_t>> free_blocks_;
    public:
        // bytes - размер выделяемой памяти в байтах, alignment - требуемое выравнивание, return указатель на выделенную память
        void* do_allocate(size_t bytes, size_t alignment) override {
            // идем по списку со свободнымт блоками
            for (auto it = free_blocks_.begin(); it !=  free_blocks_.end(); it++) {
                // учитываем выравниванивание 
                uintptr_t block_addr = (uintptr_t)it->first; // запоминаем адрес it->first
                uintptr_t aligned_addr = (block_addr + alignment - 1) & ~(alignment - 1); // ~ инвертирование байтов и побитовое &
                size_t padding = aligned_addr - block_addr; 
                void* result_ptr = (void*)aligned_addr;
                // если блок >= размеру 
                if (it->second >= bytes + padding) {
                    void* block_ptr = it->first;
                    size_t block_size = it->second;
                    free_blocks_.erase(it);
                    if (block_size > bytes + padding) {
                        free_blocks_.push_back({static_cast<char*>(block_ptr) + bytes + padding, block_size - bytes - padding});
                    }
                    if (padding > 0) {
                        free_blocks_.push_back({block_ptr, padding});
                    }
            
                    allocations_.push_back({result_ptr, bytes});
                    return result_ptr;

                }
            }
            void* new_ptr = ::operator new(bytes, std::align_val_t(alignment));
            allocations_.push_back({new_ptr, bytes});  
            return new_ptr;
        }
    
        void do_deallocate(void* ptr, size_t bytes, size_t alignment) override {
            for (auto it = allocations_.begin(); it !=  allocations_.end(); it++) {
                if (it -> first == ptr) {
                    allocations_.erase(it);
                    free_blocks_.push_back({ptr, bytes});  
                    return;
                }
            }
        }

        bool do_is_equal(const std::pmr::memory_resource& other) const noexcept override {
            return this == &other;
        }
        ~CustomMemoryResource() {
        for (auto& all : allocations_) {
            ::operator delete(all.first);
        }
        for (auto& fr : free_blocks_) {
            ::operator delete(fr.first);
        }
        allocations_.clear();
        free_blocks_.clear();
    }
};
