#pragma once
#include <vector>
template <typename T> class Stack {
    int top;
    std::vector<T>data;
public:
    Stack() : top(-1) {}
    inline size_t Size() const { return top + 1; }
    inline bool IsEmpty() const {return top == -1; }
    const T& Pop() {
        data.erase(data.end() - 1);
        data.pop_back();
        --top;
    }
    void Push(const T& item) {
        data.push_back(item);
        ++top;
    }
    inline const T& Top() const { return data.back(); }
};