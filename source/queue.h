#pragma once
// #include <vector>
#include "container.h"
template <typename T, class Container = TContQ<T>> class Queue {
	Container c;
public:
	using value_type = T;
    using size_type = size_t;
    using container_type = Container;
	explicit Queue() = default;
	explicit Queue(Container&& cont) noexcept : c(std::move(cont)) {}

	inline size_t size() const noexcept(noexcept(c.size())) { return c.size; }
	inline bool IsEmpty() const noexcept(noexcept(c.empty())) { return c.empty(); }
	
	void Pop() {
		c.pop_front();
	}
	void Push(T&& item) {
        c.push_back(std::move(item));
    }
	const T& Front() const { return c.front(); }
	const T& Back() const { return c.back(); }
	// T& Front() { return c.front(); }
};