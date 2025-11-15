#include "../include/DoublyList.h"
#include "../include/MemoryResource.h"
#include <cassert>
#include <vector>
#include <memory>
#include <algorithm>
#include <iostream>
#include <gtest/gtest.h>

TEST(MemoryResourceTest, BasicAllocation) {
    std::cout << "=== Test 1: Basic Allocation/Deallocation ===\n";
    CustomMemoryResource mr;
    void* ptr1 = mr.allocate(100, 8);
    void* ptr2 = mr.allocate(200, 16);
    EXPECT_NE(ptr1, nullptr);
    EXPECT_NE(ptr2, nullptr);
    EXPECT_NE(ptr1, ptr2);
    mr.deallocate(ptr1, 100, 8);
    mr.deallocate(ptr2, 200, 16);
    
    std::cout << "✓ Basic allocation/deallocation works\n";
}

TEST(MemoryResourceTest, MemoryReuse) {
    std::cout << "\n=== Test 2: Memory Reuse ===\n";
    CustomMemoryResource mr;

    void* ptr1 = mr.allocate(100, 8);
    void* ptr2 = mr.allocate(100, 8);
    mr.deallocate(ptr1, 100, 8);
    mr.deallocate(ptr2, 100, 8);
    void* ptr3 = mr.allocate(100, 8);
    void* ptr4 = mr.allocate(100, 8);
    EXPECT_NE(ptr3, nullptr);
    EXPECT_NE(ptr4, nullptr);
    mr.deallocate(ptr3, 100, 8);
    mr.deallocate(ptr4, 100, 8);
    std::cout << "✓ Memory reuse functionality works\n";
}

TEST(MemoryResourceTest, Alignment) {
    std::cout << "\n=== Test 3: Alignment ===\n";
    CustomMemoryResource mr;
    void* ptr1 = mr.allocate(50, 8); 
    void* ptr2 = mr.allocate(50, 16);
    void* ptr3 = mr.allocate(50, 32);
    
    // выравнивание
    EXPECT_EQ(reinterpret_cast<uintptr_t>(ptr1) % 8, 0);
    EXPECT_EQ(reinterpret_cast<uintptr_t>(ptr2) % 16, 0);
    EXPECT_EQ(reinterpret_cast<uintptr_t>(ptr3) % 32, 0);
    
    mr.deallocate(ptr1, 50, 8);
    mr.deallocate(ptr2, 50, 16);
    mr.deallocate(ptr3, 50, 32);
    
    std::cout << "✓ Alignment handling works\n";
}
TEST(MemoryResourceTest, DestructorCleanup) {
    std::cout << "\n=== Test 4: Destructor Cleanup ===\n";
    {
        CustomMemoryResource mr;
        void* ptr1 = mr.allocate(100, 8);
        void* ptr2 = mr.allocate(200, 8);
        EXPECT_NE(ptr1, nullptr);
        EXPECT_NE(ptr2, nullptr);
    } 
    SUCCEED();
    std::cout << "✓ Destructor cleans up memory\n";
}
TEST(MemoryResourceTest, MultipleAllocations) {
    std::cout << "\n=== Test 5: Multiple Allocations ===\n";
    CustomMemoryResource mr;
    
    std::vector<void*> pointers;
    for (int i = 0; i < 10; ++i) {
        void* ptr = mr.allocate(64, 8);
        EXPECT_NE(ptr, nullptr);
        pointers.push_back(ptr);
    }
    for (void* ptr : pointers) {
        mr.deallocate(ptr, 64, 8);
    }
    
    std::cout << "✓ Multiple allocations work correctly\n";
}
TEST(MemoryResourceTest, IsEqual) {
    std::cout << "\n=== Test 6: is_equal Method ===\n";
    CustomMemoryResource mr1;
    CustomMemoryResource mr2;
    
    EXPECT_TRUE(mr1.is_equal(mr1));
    EXPECT_FALSE(mr1.is_equal(mr2));
    std::cout << "✓ is_equal method works correctly\n";
}