#include <list>
template<class T>
class list {
    struct Node {
        T data = T{};
        Node* next = nullptr;
        Node* prev = nullptr;
    };

    size_t s = 0;
    Node* head = nullptr;
    Node* tail = nullptr;

    void init() {
        head = new Node{};
        tail = new Node{};
        head->next = tail;
        tail->prev = head;  
    }

public:
    list() { init(); }
    explicit list(size_t n, const T& value = T()) {
        init();
        for (std::size_t i = 0; i < n; ++i) {
            insert(end(), value);
        }
    }

    class iterator {
        Node* current = nullptr;
        friend class list<T>;

    public:
    //совместимость с std-контейнерами
        //using iterator_category = std::iterator_tag;/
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

        iterator& operator++(int) {
            iterator tmp = *this;
            ++(*this);
            return tmp;
        }

        iterator& operator--(){
            if (current) {
                current = current->prev;
            }
            return *this;
        }

        iterator operator--(int) {
            iterator tmp = *this;
            --(*this);
            return tmp;
        }

        bool operator==(const iterator& other) const {
            return current == other.current;
        }

        bool operator!=(const iterator& other) const {
            return current != other.current;
        }
    
    };

    list(const list& other) {
        init();
        for (Node* cur = other.head->next; cur != other.tail; cur = cur->next) {
            insert(end(), cur->data);
        }
    }

    ~list() {
        clear();
        delete head;
        delete tail;
    }

    list& operator=(list other) {
        std::swap(head, other.head);
        std::swap(tail, other.tail);
        std::swap(s, other.s);
        return *this;
    }

    iterator begin() noexcept {
        return iterator(head->next);
    }

    iterator end() noexcept {
        return iterator(tail);
    }

    bool empty() const noexcept {
        return s == 0;
    }

    void clear() noexcept {
        Node* cur = head->next;
        while (cur != tail) {
            Node* next_node = cur->next;
            delete cur;
            cur = next_node;
        }
        head->next = tail;
        tail->prev = head;
        s = 0;
    }

    inline size_t size() const noexcept { return s; }

    iterator insert(iterator pos, const T& value) {
        Node* next_node = pos.current;
        if (!next_node || !next_node->prev) return end();

        Node* prev_node = next_node->prev;
        Node* new_node = new Node{value, next_node, prev_node};

        prev_node->next = new_node;
        next_node->prev = new_node;
        ++s;

        return iterator(new_node);
    }

    // Удаляет элемент, на который указывает pos, и возвращает итератор на следующий за ним
    iterator erase(iterator pos) {
        Node* to_delete = pos.current;
        // Защита от удаления фиктивных узлов head и tail
        if (!to_delete || to_delete == head || to_delete == tail) {
            return end();
        }

        Node* prev_node = to_delete->prev;
        Node* next_node = to_delete->next;

        prev_node->next = next_node;
        next_node->prev = prev_node;
        delete to_delete;
        --s;

        return iterator(next_node);
    }
    void push_front(const T& value) { insert(begin(), value); }
    void push_back(const T& value) { insert(end(), value); }
    void pop_front() { if (!empty()) erase(begin()); }
    void pop_back() { if (!empty()) erase(--end()); }

};