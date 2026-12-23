#include "gtest/gtest.h"
#include "forward_list.h"

TEST(ForwardList, DefaultAndSizeConstructors) {
    forward_list<int> empty_list;
    EXPECT_TRUE(empty_list.empty());
    EXPECT_EQ(empty_list.begin(), empty_list.end());

    forward_list<int> sized_list(5, 10);
    EXPECT_FALSE(sized_list.empty());
    
    std::vector<int> actual(sized_list.begin(), sized_list.end());
    EXPECT_EQ(actual, (std::vector<int>{10, 10, 10, 10, 10}));
}

TEST(ForwardList, InsertAndEraseAfter) {
    forward_list<int> fl;
    
    // Вставка в начало через before_begin()
    auto it1 = fl.insert(fl.before_begin(), 10); // [10]
    auto it2 = fl.insert(it1, 30);               // [10, 30]
    fl.insert(it1, 20);                          // [10, 20, 30]

    std::vector<int> actual(fl.begin(), fl.end());
    EXPECT_EQ(actual, (std::vector<int>{10, 20, 30}));

    // Удаление из середины (после 10)
    auto next_it = fl.erase(fl.begin()); // [10, 30]
    EXPECT_EQ(*next_it, 30);

    // Удаление первого элемента через before_begin()
    fl.erase(fl.before_begin()); // [30]
    EXPECT_EQ(*fl.begin(), 30);
}

TEST(ForwardList, CopyAndAssignment) {
    forward_list<int> fl1;
    fl1.insert(fl1.before_begin(), 2);
    fl1.insert(fl1.before_begin(), 1); // [1, 2]

    // Конструктор копирования
    forward_list<int> fl2(fl1);
    *fl2.begin() = 99;
    EXPECT_EQ(*fl1.begin(), 1);
    EXPECT_EQ(*fl2.begin(), 99);

    // Оператор присваивания
    forward_list<int> fl3;
    fl3 = fl1;
    EXPECT_EQ(*fl3.begin(), 1);
}

TEST(ForwardList, DeleteDublicates) {
    std::vector<int> v = { 4, 2, 4, 5, 2, 1, 5, 4 };
    forward_list<int> fl;
    auto it = fl.before_begin();
    for (int val : v) {
        it = fl.insert(it, val);
    }
    EXPECT_EQ(fl.size(), 8u);

    fl.delete_duplicates();

    std::vector<int> actual(fl.begin(), fl.end());
    EXPECT_EQ(actual, (std::vector<int>{4, 2, 5, 1}));
    EXPECT_EQ(fl.size(), 4u);

    // Список без дубликатов не должен измениться
    std::vector<int> g = { 1, 2, 3, 4, 5 };
    forward_list<int> fl2;
    auto it2 = fl2.before_begin();
    for (int val : g) {
        it2 = fl2.insert(it2, val);
    }

    fl2.delete_duplicates();
    std::vector<int> actual2(fl2.begin(), fl2.end());
    EXPECT_EQ(actual2, (std::vector<int>{1, 2, 3, 4, 5}));
    EXPECT_EQ(fl2.size(), 5u);
}

