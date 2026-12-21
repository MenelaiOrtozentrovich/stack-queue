#include "queue.h"
#include "strategies.h"
#include "gtest/gtest.h"
#include <deque>
#include <string>
#include <vector>

TEST(Queue, Constructor_Empty) {
    Queue<int> q;
    EXPECT_TRUE(q.IsEmpty());
}

TEST(Queue, can_get_size_from_empty) {
    Queue<int> q;
    EXPECT_EQ(q.Size(), 0);
}

TEST(StrategyTest, CalculatesBlockSizeCorrectly) {
    EXPECT_EQ(Fixed_size_strategy<int>::define_block_size(), 512 / sizeof(int));

    struct LargeStruct {
        char data[1024];
    };
    EXPECT_EQ(Fixed_size_strategy<LargeStruct>::define_block_size(), 1);
}

TEST(QueueTest, DefaultContainerFIFO) {
    Queue<int> q;
    EXPECT_TRUE(q.IsEmpty());
    EXPECT_EQ(q.Size(), 0);

    q.Push(1);
    q.Push(2);
    q.Push(3);

    EXPECT_FALSE(q.IsEmpty());
    EXPECT_EQ(q.Size(), 3);
    EXPECT_EQ(q.Front(), 1);
    EXPECT_EQ(q.Back(), 3);

    q.Pop();
    EXPECT_EQ(q.Front(), 2);
    EXPECT_EQ(q.Size(), 2);

    q.Pop();
    EXPECT_EQ(q.Front(), 3);

    q.Pop();
    EXPECT_TRUE(q.IsEmpty());
    EXPECT_THROW(q.Pop(), std::out_of_range);
}

TEST(QueueTest, ConstructFromExistingContainer) {
    TContQ<int> cont(2);
    cont.push_back(100);
    cont.push_back(200);
    cont.push_back(300);

    Queue<int> q(std::move(cont));
    EXPECT_EQ(q.Size(), 3);
    EXPECT_EQ(q.Front(), 100);
    EXPECT_EQ(q.Back(), 300);
}
