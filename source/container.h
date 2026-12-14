#include "strategies.h"
// Контейнер по типу deque
template <typename T, class Strategy = Fixed_size_strategy<T>> class TContQ {
    size_t block_size;
    size_t size_cont = 0;
    size_t front_used = 0;
    size_t back_used;
    struct Node {
        T* data = nullptr;
        Node* next = nullptr;
        Node* prev = nullptr;
    };
    Node* begin_block = nullptr;
    Node* end_block = nullptr;
public:
    TContQ(size_t block_size = Strategy::define_block_size()) : block_size(block_size) {
        Node::data = new T[block_size];
        back_free = block_size;
    }
    TContQ(const TCont& t) = delete;
    TContQ operator=(const TContQ& t) = delete;
    void push_back(const T&){

    }
    void pop_front(){
        if (front_free == 0){
            
        }
    }
    ~TContQ(){

    }
    const T& front() const {

    }
    t& front(){

    }
    class Iterator{
        T* current = nullptr;
    public:
        iterator(T* curr) :current(curr) {};
        iterator operator++(){
            current++;
            return *this;
        }
    }
    iterator begin() {
		return iterator(data);
	}
	iterator end() {
		return iterator(data + size);
	}
};