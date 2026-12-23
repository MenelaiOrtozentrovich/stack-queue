#include <cstddef>
#include <iterator>
#include <utility>

template<class T>
class forward_list {
    struct Node {
        T data = T{};
        Node* next = nullptr;
    };

    Node* head = nullptr;

    void init_head() {
        head = new Node{};
    }

    size_t s = 0;

public:
    class iterator {
        Node* current = nullptr;
        friend class forward_list<T>;

    public:
    //совместимость с std-контейнерами
        using iterator_category = std::forward_iterator_tag;
        using value_type = T;
        using difference_type = std::ptrdiff_t;
        using pointer = T*;
        using reference = T&;
        explicit iterator(Node* node = nullptr) : current(node) {}

        reference operator*() const { return current->data; }
        pointer operator->() const { return &(current->data); }

        // Префиксный инкремент (++it)
        iterator& operator++() {
            if (current) {
                current = current->next;
            }
            return *this;
        }

        // Постфиксный инкремент (it++)
        iterator operator++(int) {
            iterator tmp = *this;
            ++(*this);
            return tmp;
        }

        bool operator==(const iterator& other) const {
            return current == other.current;
        }

        bool operator!=(const iterator& other) const {
            return current != other.current;
        }
    };

    forward_list() {
        init_head();
    }

    explicit forward_list(size_t n, const T& value = T()) {
        init_head();
        s = n;
        Node* cur = head;
        for (size_t i = 0; i < n; ++i) {
            cur->next = new Node{value, nullptr};
            cur = cur->next;
        }
    }

    forward_list(const forward_list& other) {
        init_head();
        Node* cur_other = other.head->next;
        Node* cur_this = head;
        s = other.s;
        while (cur_other) {
            cur_this->next = new Node{cur_other->data, nullptr};
            cur_this = cur_this->next;
            cur_other = cur_other->next;
        }
    }

    forward_list& operator=(forward_list other) {
        std::swap(head, other.head);
        std::swap(s, other.s);
        return *this;
    }

    ~forward_list() {
        clear();
        delete head;
    }

    iterator before_begin() noexcept {
        return iterator(head);
    }

    iterator begin() noexcept {
        return iterator(head->next); // первый не head эл-т
    }

    iterator end() noexcept {
        return iterator(nullptr);
    }

    bool empty() const noexcept {
        return head->next == nullptr;
    }

    void clear() noexcept {
        Node* cur = head->next;
        while (cur) {
            Node* next_node = cur->next;
            delete cur;
            cur = next_node;
        }
        head->next = nullptr;
        s = 0;
    }

    inline size_t size() const noexcept { return s; }

    // Вставка ПОСЛЕ узла, на который указывает prev
    iterator insert(iterator prev, const T& value) {
        Node* prev_node = prev.current;
        if (!prev_node) return end();

        Node* new_node = new Node{ value, prev_node->next };
        prev_node->next = new_node;
        ++s;
        return iterator(new_node);
    }


    // Удаление узла ПОСЛЕ узла, на который указывает prev
    iterator erase(iterator prev) {
        Node* prev_node = prev.current;
        if (!prev_node || !prev_node->next) return end();

        Node* to_delete = prev_node->next;
        prev_node->next = to_delete->next;
        delete to_delete;
        --s;
        return iterator(prev_node->next);
    }

    void delete_duplicates() { // O(n^2) time, O(1) mem
        Node* cur = head->next;
        while (cur) {
            Node* prev = cur;
            while (prev->next) {
                if (prev->next->data == cur->data) {
                    // erase_after удалит prev->next и сам сделает --s
                    erase(iterator(prev));
                }
                else {
                    prev = prev->next;
                }
            }
            cur = cur->next;
        }
    }

};
