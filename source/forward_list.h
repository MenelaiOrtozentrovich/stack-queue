template<class T> class forward_list {
    struct Node {
        T data = T{};
        Node* Next = nullptr;
        ~Node() { delete[] data; }
    };
    Node* first = nullptr;
public:
    List(int n, T value = T()) {
        if (n == 0) return;
        Node* cur = new Node{value, nullptr};
        first = cur;
        for (int i = 1; i < n; i++){
            Node* tmp = new Node{value, nullptr};
            cur -> next = tmp;
            cur = cur -> next;
        }
    }
    ~List() {
        Node* cur = first;
        while (cur) {
            Node* next = cur -> next;
            delete cur;
            cur = next;
        }
        for (Node* cur = first; cur; cur = cur -> next) {
            cur = next;
        }
    }
    List(const List& other) {
        Node* cur = other.first;
        Node* tmp = new Node{cur->data};
        first = tmp;
        cur = cur->data;
        while (cur) {
            Node* tmp2 = new Node{cur->data};
            tmp->next = tmp2;
            tmp = tmp2;
            cur = cur->next;
        }
    }
    // List copy(*this)
    // *this = std::move(copy)
    clear(){

    }
    Node* insert(Node* prev, const T& value){
        Node* save = prev -> next;
        prev -> next = new Node{value};
        prev->next->next = save;
        return prev->next;
    }
    // Node* insert_front
    Node* errase(Node* prev) {
        Node* save = prev.next;
        prev -> next = save->next;
        delete save;
        return prev->next;
    }
    // Node* erase_front
    
    class Iterator{
        I
    };
};