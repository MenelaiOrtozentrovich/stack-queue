#include "queue.h"
#include "gtest/gtest.h"
#include <vector>
#include <string>
#include <random>

TEST(Queue, Constuctor_Empty) {
    Queue<int> q;
    EXPECT_TRUE(q.IsEmpty());
}

TEST(Stack, can_get_size_from_empty) {
    Queue<int> q;
    EXPECT_EQ(q.Size(), 0);
}