#include "stack.h"
#include "gtest/gtest.h"
#include <vector>
#include <string>
#include <random>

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

TEST(Stack, work_with_espessial_type) {
    Stack<std::vector<std::string>> s;
    std::vector<std::string> v;
    v.push_back("hello");
    v.push_back("world");
    v.push_back("!!!");
    s.Push(v);
    v.pop_back();
    s.Push(v);
    EXPECT_EQ(s.Top(), v);
    s.Pop();
    v.push_back("!!!");
    EXPECT_EQ(s.Top(), v);
    s.Pop();
    EXPECT_TRUE(s.IsEmpty());
}

TEST(Stack, many_push) {
    Stack<int> s;
    for (int i = 0; i < 100'000; ++i) {
        s.Push(i);
    }
    EXPECT_EQ(s.Size(), 100'000);
}

TEST(Stack, many_push_and_pop) {
    Stack<int> s;
    for (int i = 0; i < 100'000; ++i) {
        s.Push(i);
    }
    for (int i = 100'000; i > 0; --i) {
        int j = s.Top();
        s.Pop();
    }
    EXPECT_TRUE(s.IsEmpty());
}

TEST(Stack, stress_push_pop) {
    Stack<int> s;

    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> dist(0, 1);

    for (int i = 0; i < 10; ++i) {
        s.Push(dist(gen));
    }

    ASSERT_NO_THROW(
        for (int i = 0; i < 10'000; ++i) {
            if (dist(gen)) {
                s.Push(i);
            }
            else {
                try {
                    s.Pop();
                }
                catch (const std::out_of_range&) {}
            }
        }
            );
}

TEST(Stack, can_edit_with_top){
    Stack<int> s;
    s.Push(8);
    s.Top() = 5;
    EXPECT_EQ(s.Top(), 5);

}

TEST(Stack, can_use_const){
    Stack<int> s;
    for (int i = 0; i < 10; i++){
        s.Push(i);

    }
    const Stack<int> sc = s;
    EXPECT_EQ(9, sc.Top());
}
