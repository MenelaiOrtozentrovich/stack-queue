#include "queue.h"
#include "gtest/gtest.h"

TEST(TContQTest, InitialStateIsEmpty) {
    TContQ<int> cont;
    EXPECT_TRUE(cont.empty());
    EXPECT_EQ(cont.size(), 0);
}

TEST(TContQTest, ThrowsOnEmptyAccessAndPop) {
    TContQ<int> cont;
    EXPECT_THROW(cont.front(), std::out_of_range);
    EXPECT_THROW(cont.back(), std::out_of_range);
    EXPECT_THROW(cont.pop_front(), std::out_of_range);

    // Проверка const-версий методов
    const TContQ<int>& const_cont = cont;
    EXPECT_THROW(const_cont.front(), std::out_of_range);
    EXPECT_THROW(const_cont.back(), std::out_of_range);
}

TEST(TContQTest, SingleBlockPushAndPop) {
    TContQ<int> cont(4);

    cont.push_back(10);
    cont.push_back(20);
    cont.push_back(30);

    EXPECT_FALSE(cont.empty());
    EXPECT_EQ(cont.size(), 3);
    EXPECT_EQ(cont.front(), 10);
    EXPECT_EQ(cont.back(), 30);

    cont.pop_front();
    EXPECT_EQ(cont.size(), 2);
    EXPECT_EQ(cont.front(), 20);
    EXPECT_EQ(cont.back(), 30);

    cont.pop_front();
    cont.pop_front();
    EXPECT_TRUE(cont.empty());
    EXPECT_EQ(cont.size(), 0);
}

TEST(TContQTest, MultiBlockTransitions) {
    const size_t block_cap = 3;
    const int total_elements = 10;
    TContQ<int> cont(block_cap);

    for (int i = 0; i < total_elements; ++i) {
        cont.push_back(i * 100);
        EXPECT_EQ(cont.front(), 0);
        EXPECT_EQ(cont.back(), i * 100);
        EXPECT_EQ(cont.size(), static_cast<size_t>(i + 1));
    }

    for (int i = 0; i < total_elements; ++i) {
        EXPECT_EQ(cont.front(), i * 100);
        EXPECT_EQ(cont.back(), (total_elements - 1) * 100);
        cont.pop_front();
    }

    EXPECT_TRUE(cont.empty());
    EXPECT_THROW(cont.pop_front(), std::out_of_range);
}

TEST(TContQTest, ReuseAfterFullDrain) {
    TContQ<std::string> cont(2);

    // Заполняем 2 блока
    cont.push_back("one");
    cont.push_back("two");
    cont.push_back("three");

    // Полностью очищаем
    cont.pop_front();
    cont.pop_front();
    cont.pop_front();
    EXPECT_TRUE(cont.empty());

    // Повторно добавляем элементы после полного опустошения
    cont.push_back("alpha");
    cont.push_back("beta");
    cont.push_back("gamma");

    EXPECT_EQ(cont.size(), 3);
    EXPECT_EQ(cont.front(), "alpha");
    EXPECT_EQ(cont.back(), "gamma");
}

TEST(TContQTest, IteratorTraversalAcrossBlocks) {
    TContQ<int> cont(3);
    std::vector<int> expected = {1, 2, 3, 4, 5, 6, 7};

    for (int x : expected) {
        cont.push_back(x);
    }

    // Удалим пару элементов спереди, чтобы front_idx был != 0
    cont.pop_front();
    cont.pop_front();
    expected = {3, 4, 5, 6, 7};

    std::vector<int> actual;
    for (auto it = cont.begin(); it != cont.end(); ++it) {
        actual.push_back(*it);
    }

    EXPECT_EQ(actual, expected);
}

TEST(TContQTest, MoveSemantics) {
    TContQ<int> cont1(2);
    cont1.push_back(11);
    cont1.push_back(22);
    cont1.push_back(33);

    // Move-конструктор
    TContQ<int> cont2(std::move(cont1));
    EXPECT_TRUE(cont1.empty());
    EXPECT_EQ(cont2.size(), 3);
    EXPECT_EQ(cont2.front(), 11);
    EXPECT_EQ(cont2.back(), 33);

    // Move-присваивание
    TContQ<int> cont3(2);
    cont3.push_back(999);
    cont3 = std::move(cont2);

    EXPECT_TRUE(cont2.empty());
    EXPECT_EQ(cont3.size(), 3);
    EXPECT_EQ(cont3.front(), 11);
    EXPECT_EQ(cont3.back(), 33);
}