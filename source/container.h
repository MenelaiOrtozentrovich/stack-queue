#pragma once
#include <cstddef>
#include <stdexcept>
#include <utility>
#include "strategies.h"

template <typename T, class Strategy = Fixed_size_strategy<T>>
class TContQ {
    size_t block_size;
    size_t sz = 0;
    size_t front_idx = 0;
    size_t back_free = 0;

    struct Node {
        T* data = nullptr;
        Node* next = nullptr;
        Node* prev = nullptr;
        size_t capacity = 0;

        Node() = default;
        explicit Node(size_t cap) : data(new T[cap]), capacity(cap) {}
        ~Node() { delete[] data; }
    };

    Node* front_block = nullptr;
    Node* back_block = nullptr;

    void clear_nodes() noexcept {
        Node* cur = front_block;
        while (cur) {
            Node* next_tmp = cur->next;
            delete cur;
            cur = next_tmp;
        }
        front_block = back_block = nullptr;
        sz = 0;
        front_idx = 0;
        back_free = 0;
    }

public:
    explicit TContQ(size_t b_size = Strategy::define_block_size())
        : block_size(b_size > 0 ? b_size : 1) {
        Node* n = new Node(block_size);
        front_block = back_block = n;
        front_idx = 0;
        back_free = block_size;
    }

    TContQ(const TContQ&) = delete;
    TContQ& operator=(const TContQ&) = delete;

    TContQ(TContQ&& other) noexcept
        : block_size(other.block_size),
          sz(other.sz),
          front_idx(other.front_idx),
          back_free(other.back_free),
          front_block(other.front_block),
          back_block(other.back_block) {
        other.front_block = nullptr;
        other.back_block = nullptr;
        other.sz = 0;
        other.front_idx = 0;
        other.back_free = 0;
    }

    TContQ& operator=(TContQ&& other) noexcept {
        if (this != &other) {
            clear_nodes();
            block_size = other.block_size;
            sz = other.sz;
            front_idx = other.front_idx;
            back_free = other.back_free;
            front_block = other.front_block;
            back_block = other.back_block;

            other.front_block = nullptr;
            other.back_block = nullptr;
            other.sz = 0;
            other.front_idx = 0;
            other.back_free = 0;
        }
        return *this;
    }

    ~TContQ() {
        clear_nodes();
    }

    size_t size() const noexcept { return sz; }
    bool empty() const noexcept { return sz == 0; }

    void push_back(const T& value) {
        if (back_free == 0) {
            Node* n = new Node(block_size);
            n->prev = back_block;
            back_block->next = n;
            back_block = n;
            back_free = block_size;
        }
        size_t insert_idx = block_size - back_free;
        back_block->data[insert_idx] = value;
        --back_free;
        ++sz;
    }

    void push_back(T&& value) {
        if (back_free == 0) {
            Node* n = new Node(block_size);
            n->prev = back_block;
            back_block->next = n;
            back_block = n;
            back_free = block_size;
        }
        size_t insert_idx = block_size - back_free;
        back_block->data[insert_idx] = std::move(value);
        --back_free;
        ++sz;
    }

    void pop_front() {
        if (sz == 0) {
            throw std::out_of_range("TContQ::pop_front(): container is empty");
        }
        --sz;
        ++front_idx;

        if (sz == 0) {
            front_idx = 0;
            back_free = block_size;
        } else if (front_idx == block_size) {
            Node* old_front = front_block;
            front_block = front_block->next;
            front_block->prev = nullptr;
            delete old_front;
            front_idx = 0;
        }
    }

    T& front() {
        if (sz == 0) throw std::out_of_range("TContQ::front(): empty");
        return front_block->data[front_idx];
    }

    const T& front() const {
        if (sz == 0) throw std::out_of_range("TContQ::front(): empty");
        return front_block->data[front_idx];
    }

    T& back() {
        if (sz == 0) throw std::out_of_range("TContQ::back(): empty");
        size_t last_idx = block_size - back_free - 1;
        return back_block->data[last_idx];
    }

    const T& back() const {
        if (sz == 0) throw std::out_of_range("TContQ::back(): empty");
        size_t last_idx = block_size - back_free - 1;
        return back_block->data[last_idx];
    }

    class Iterator {
        Node* node = nullptr;
        size_t index = 0;
        size_t b_size = 0;

    public:
        Iterator() = default;
        Iterator(Node* n, size_t idx, size_t bs) : node(n), index(idx), b_size(bs) {}

        T& operator*() const { return node->data[index]; }
        T* operator->() const { return &node->data[index]; }

        Iterator& operator++() {
            ++index;
            if (index == b_size) {
                node = node->next;
                index = 0;
            }
            return *this;
        }

        Iterator operator++(int) {
            Iterator tmp = *this;
            ++(*this);
            return tmp;
        }

        bool operator==(const Iterator& other) const {
            return node == other.node && index == other.index;
        }

        bool operator!=(const Iterator& other) const {
            return !(*this == other);
        }
    };

    Iterator begin() {
        if (sz == 0) return end();
        return Iterator(front_block, front_idx, block_size);
    }

    Iterator end() {
        if (sz == 0) return Iterator(nullptr, 0, block_size);
        size_t end_idx = block_size - back_free;
        if (end_idx == block_size) {
            return Iterator(nullptr, 0, block_size);
        }
        return Iterator(back_block, end_idx, block_size);
    }
};
