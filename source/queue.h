#pragma once
#include <cstddef>
#include <utility>
#include "container.h"

template <typename T, class Container = TContQ<T>>
class Queue {
    Container c;

public:
    using value_type = T;
    using size_type = size_t;
    using container_type = Container;

    Queue() = default;
    explicit Queue(Container&& cont) noexcept : c(std::move(cont)) {}

    size_type Size() const noexcept(noexcept(c.size())) { return c.size(); }
    size_type size() const noexcept(noexcept(c.size())) { return c.size(); }
    bool IsEmpty() const noexcept(noexcept(c.empty())) { return c.empty(); }

    void Pop() {
        c.pop_front();
    }

    void Push(const T& item) {
        c.push_back(item);
    }

    void Push(T&& item) {
        c.push_back(std::move(item));
    }

    T& Front() { return c.front(); }
    const T& Front() const { return c.front(); }

    T& Back() { return c.back(); }
    const T& Back() const { return c.back(); }
};
