#include <iostream>
#include <cassert>
#include <vector>
#include <string>
#include "graph.h"
#include "queue.h"
#include "stack.h"

std::vector<int> BFS(Graph& gr, int s) {
    Queue<int> q;
    q.Push(s);
    std::vector<bool> label(gr.size(), false);
    std::vector<int> path(gr.size(), -1);
    path[s] = 0;
    label[s] = true;
    while (!q.IsEmpty()) {
        int c = q.Front();
        q.Pop();
        for (int n : gr.neighbors(c)) {
            if (!label[n]) {
                label[n] = true;
                q.Push(n);
                path[n]=path[c] + 1;
            }
        }
    }
    return path;
}

void test_bfs() {
    const int rows = 50;
    const int cols = 50;
    Graph gr(rows * cols);

    auto id = [cols](int r, int c) { return r * cols + c; };
    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < cols; ++c) {
            if (r + 1 < rows) gr.add_edge(id(r, c), id(r + 1, c));
            if (c + 1 < cols) gr.add_edge(id(r, c), id(r, c + 1));
        }
    }

    std::vector<int> dist = BFS(gr, 0);

    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < cols; ++c) {
            assert(dist[id(r, c)] == r + c);
        }
    }

    std::cout << gr.size() << " vertexes.\n" << 
    "Distant from (0, 0) to (49, 49): " << dist[id(rows - 1, cols - 1)] << "\n";
}

bool DFS_cycle(Graph& gr, int k) { //наличие цикла
    Stack<int> s;
    s.Push(k); // k определяет, в какой компоненте связности искать
    std::vector<bool> label(gr.size(), false);
    std::vector<int> parent(gr.size(), -1);
    label[k] = true;
    while (!s.IsEmpty()) {
        int c = s.Top();
        s.Pop();
        for (int n : gr.neighbors(c)) {
            if (!label[n]) {
                label[n] = true;
                parent[n] = c;
                s.Push(n);
            }
            else if (n != parent[c]) {
                return true;
            }
        }
    }
    return false;
}

void test_dfs() {
    int n = 9;
    Graph tree(n);
    for (int i = 2; i < n; i++) {
        tree.add_edge(1, i);
    }
    assert(DFS_cycle(tree, 1) == false);
    std::cout << "Tree has no cycle\n";
    n = 15;
    Graph g1(n);
    for (int i = 2; i < n/2; i++) {
        g1.add_edge(i - 1, i);
    }
    for (int i = 8; i < n; i++) {
        g1.add_edge(i - 1, i);
    }
    g1.add_edge(14, 10);
    assert(DFS_cycle(g1, 1) == false);
    std::cout << "One component has no cycle\n";
    assert(DFS_cycle(g1, 7) == true);
    std::cout << "The other component has a cycle\n";
}

bool translator(const std::string& str) {
    Stack<char> s;
    enum class State {
        EXPECT_OPEN, // Стек пуст
        EXPECT_OPEN_OR_CLOSE // В стеке есть скобки: ждем открывающую или парную закрывающую
    };

    const int n = 3;
    const char open[] = {'(', '{', '['};
    const char close[] = {')', '}', ']'};

    auto find_index = [&](char c, const char arr[]) {
        for (int i = 0; i < n; ++i) {
            if (arr[i] == c) return i;
        }
        return -1;
    };

    State st = State::EXPECT_OPEN;

    for (char c : str) {
        int open_idx = find_index(c, open);
        int close_idx = find_index(c, close);

        if (open_idx == -1 && close_idx == -1) {
            return false;
        }

        switch (st) {
            case State::EXPECT_OPEN:
                if (open_idx != -1) {
                    s.Push(c);
                    st = State::EXPECT_OPEN_OR_CLOSE;
                } else {
                    return false;
                }
                break;

            case State::EXPECT_OPEN_OR_CLOSE:
                if (open_idx != -1) {
                    s.Push(c);
                } else {
                    // закрывающая скобка, проверяем вершину стека
                    if (s.Top() != open[close_idx]) {
                        return false; // разные скобки
                    }
                    s.Pop();
                    // Стек опустел
                    if (s.IsEmpty()) {
                        st = State::EXPECT_OPEN;
                    }
                }
                break;
        }
    }

    // После прохода всей строки стек должен быть пуст (состояние EXPECT_OPEN)
    return st == State::EXPECT_OPEN && s.IsEmpty();
}


void test_translator(){
    assert(translator("()()()(({[([][])]})){}[{}]") == true);
    assert(translator("(") == false);
    assert(translator(")[{{]") == false);
    assert(translator("-") == false);
    assert(translator("(.)") == false);
    std::cout << "All tests runed";
}

int main() {
// Тест на большом графе-решётке 50 x 50 = 2500 вершин
    test_bfs();
    test_dfs();
    test_translator();
    return 0;
}
