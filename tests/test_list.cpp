#include "gtest/gtest.h"
#include "list.h"
#include <vector>

TEST(List, PushPopAndSize) {
    list<int> l;
    EXPECT_TRUE(l.empty());
    EXPECT_EQ(l.size(), 0u);

    l.push_back(20);
    l.push_front(10);
    l.push_back(30); // [10, 20, 30]

    EXPECT_EQ(l.size(), 3u);
    EXPECT_EQ(*l.begin(), 10);
    EXPECT_EQ(*(--l.end()), 30); // Проверка декремента от end()

    l.pop_front(); // [20, 30]
    l.pop_back();  // [20]
    EXPECT_EQ(l.size(), 1u);
    EXPECT_EQ(*l.begin(), 20);
}

TEST(List, BidirectionalTraversal) {
    list<int> l;
    l.push_back(1);
    l.push_back(2);
    l.push_back(3);

    // Проход назад от end() до begin()
    std::vector<int> reversed;
    for (auto it = l.end(); it != l.begin(); ) {
        --it;
        reversed.push_back(*it);
    }
    EXPECT_EQ(reversed, (std::vector<int>{3, 2, 1}));
}

TEST(List, InsertAndErase) {
    list<int> l(2, 100); // [100, 100]
    auto it = ++l.begin();
    
    // Вставка перед вторым элементом
    auto inserted = l.insert(it, 50); // [100, 50, 100]
    EXPECT_EQ(*inserted, 50);
    EXPECT_EQ(l.size(), 3u);

    // Удаление вставленного элемента
    auto after_erased = l.erase(inserted); // [100, 100]
    EXPECT_EQ(*after_erased, 100);
    EXPECT_EQ(l.size(), 2u);
}
