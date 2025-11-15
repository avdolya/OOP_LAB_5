#include "../include/DoublyList.h"
#include "../include/MemoryResource.h"
#include <cassert>
#include <vector>
#include <memory>
#include <algorithm>
#include <iostream>
#include <gtest/gtest.h>

class DoublyListTest : public ::testing::Test {
protected:
    void SetUp() override {
        mr = std::make_unique<CustomMemoryResource>();
        list = std::make_unique<DoublyList<int>>(mr.get());
    }

    void TearDown() override {
        list.reset();
        mr.reset();
    }

    std::unique_ptr<CustomMemoryResource> mr;
    std::unique_ptr<DoublyList<int>> list;
};

TEST_F(DoublyListTest, EmptyList) {
    EXPECT_TRUE(list->empty());
    EXPECT_EQ(list->size(), 0);
}

TEST_F(DoublyListTest, PushBack) {
    list->push_back(1);
    EXPECT_FALSE(list->empty());
    EXPECT_EQ(list->size(), 1);

    list->push_back(2);
    EXPECT_EQ(list->size(), 2);
}

TEST_F(DoublyListTest, PushFront) {
    list->push_front(1);
    EXPECT_EQ(list->size(), 1);

    list->push_front(2);
    EXPECT_EQ(list->size(), 2);
}

TEST_F(DoublyListTest, PopBack) {
    list->push_back(1);
    list->push_back(2);
    list->pop_back();
    EXPECT_EQ(list->size(), 1);
    list->pop_back();
    EXPECT_TRUE(list->empty());
}

TEST_F(DoublyListTest, PopFront) {
    list->push_front(1);
    list->push_front(2);
    list->pop_front();
    EXPECT_EQ(list->size(), 1);
    list->pop_front();
    EXPECT_TRUE(list->empty());
}

TEST_F(DoublyListTest, Iterator) {
    list->push_back(1);
    list->push_back(2);
    list->push_back(3);

    auto it = list->begin();
    EXPECT_EQ(*it, 1);
    ++it;
    EXPECT_EQ(*it, 2);
    it++;
    EXPECT_EQ(*it, 3);
    ++it;
    EXPECT_EQ(it, list->end());
}

TEST_F(DoublyListTest, RangeBasedFor) {
    list->push_back(1);
    list->push_back(2);
    list->push_back(3);

    std::vector<int> values;
    for (int value : *list) {
        values.push_back(value);
    }

    EXPECT_EQ(values, std::vector<int>({1, 2, 3}));
}

TEST_F(DoublyListTest, CopyConstructor) {
    list->push_back(1);
    list->push_back(2);
    list->push_back(3);

    DoublyList<int> copy(*list);
    EXPECT_EQ(copy.size(), 3);

    auto it = copy.begin();
    EXPECT_EQ(*it, 1);
    ++it;
    EXPECT_EQ(*it, 2);
    ++it;
    EXPECT_EQ(*it, 3);
}

TEST_F(DoublyListTest, AssignmentOperator) {
    list->push_back(1);
    list->push_back(2);
    list->push_back(3);

    DoublyList<int> copy;
    copy = *list;
    EXPECT_EQ(copy.size(), 3);

    auto it = copy.begin();
    EXPECT_EQ(*it, 1);
    ++it;
    EXPECT_EQ(*it, 2);
    ++it;
    EXPECT_EQ(*it, 3);
}

TEST_F(DoublyListTest, ComplexType) {
    DoublyList<std::string> string_list(mr.get());
    string_list.push_back("hello");
    string_list.push_back("world");

    auto it = string_list.begin();
    EXPECT_EQ(*it, "hello");
    ++it;
    EXPECT_EQ(*it, "world");
}

TEST_F(DoublyListTest, Clear) {
    list->push_back(1);
    list->push_back(2);
    list->clear();
    EXPECT_TRUE(list->empty());
    EXPECT_EQ(list->size(), 0);
}