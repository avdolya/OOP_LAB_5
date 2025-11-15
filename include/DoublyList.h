#include <list>
#include <iostream>
#include <memory_resource>
#include "../include/MemoryResource.h" 

template <typename T>
class DoublyList {
    private:
        std::list<T, std::pmr::polymorphic_allocator<T>> data_;
    public:
        explicit DoublyList(std::pmr::memory_resource* mr = std::pmr::get_default_resource()) : data_(mr) {} 
        void push_back(const T& value) { data_.push_back(value); }
        void push_front(const T& value) { data_.push_front(value); }
        void pop_back() { data_.pop_back(); }
        void pop_front() { data_.pop_front(); }
        bool empty() const { return data_.empty(); }
        size_t size() const { return data_.size(); }
        void clear() { data_.clear(); }

        class Iterator {
            public:
                using iterator_category = std::forward_iterator_tag;
                using value_type = T;
                using difference_type = std::ptrdiff_t;
                using pointer = T*;
                using reference = T&;

            private:
                typename std::list<T, std::pmr::polymorphic_allocator<T>>::iterator it_;
            public:
                Iterator(typename std::list<T, std::pmr::polymorphic_allocator<T>>::iterator it) : it_(it) {}
                reference operator*() { return *it_; }
                pointer operator->() { return &*it_; }

                Iterator& operator++() { 
                    ++it_; 
                    return *this; 
                }

                Iterator operator++(int) { 
                    Iterator tmp = *this; 
                    ++it_; 
                    return tmp; 
                }

                bool operator==(const Iterator& other) const { 
                    return it_ == other.it_; 
                }

                bool operator!=(const Iterator& other) const { 
                    return it_ != other.it_; 
                }
        };
        Iterator begin() { return Iterator(data_.begin()); }
        Iterator end() { return Iterator(data_.end()); }


};

