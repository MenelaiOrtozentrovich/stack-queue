#pragma once
// #include <vector>
#include "container.h"
template <typename T, class Container = TContQ<T>> class Queue {
	Container c;
public:
	// using size = typename Container::size;
	// using
	explicit Queue(const Container& cont) : c(cont) {}
	explicit Queue(const Container& cont) : c(cont) {}

	inline size_t Size() const noexcept(noexcept(c.size())) { return c.size; }
	inline bool IsEmpty() const noexcept(noexcept(c.size())) { return c.size == 0; }
	
	void Pop() noexcept(noexcept(c.pop_front())) {
		c.pop_front();
	}
	void Push(const T& item) { c.push_back(item); }
	const T& Front() const { return c.front(); }
	// T& Front() { return c.front(); }
};