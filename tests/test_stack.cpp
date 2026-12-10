#include "stack.h"
#include "gtest/gtest.h"

TEST(Stack, Constuctor_Empty) {
    Stack<int> s;
    EXPECT_TRUE(s.IsEmpty());
}

TEST(Stack, can_get_size_from_empty) {
    Stack<int> s;
    EXPECT_EQ(s.Size(), 0);
}

TEST(Stack, can_push_element) {
    Stack<int> s;
    ASSERT_NO_THROW(s.Push(5));
}

TEST(Stack, is_not_empty) {
    Stack<int> s;
    s.Push(5);
    EXPECT_FALSE(s.IsEmpty());
}

TEST(Stack, can_push_and_pop_elements) {
    Stack<double> s;
    s.Push(5.5);
    ASSERT_NO_THROW(s.Pop());
}

TEST(Stack, work_top_method) {
    Stack<double> s;
    s.Push(5.5);
    EXPECT_EQ(s.Top(), 5.5);
}

TEST(Stack, throw_when_try_to_read_an_emty) {
    Stack<double> s;
    ASSERT_ANY_THROW(s.Top());
}

TEST(Stack, throw_when_try_to_pop_on_empt) {
    Stack<double> s;
    ASSERT_ANY_THROW(s.Pop());
}
