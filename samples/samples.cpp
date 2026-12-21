#include <iostream>
#include <cassert>
#include <vector>
#include "graph.h"
#include "queue.h"
#include "stack.h"

std::vector<int> BFS(Graph& gr, int s) {
    Queue<int> q;
    q.Push(s);
    std::vector<bool> label(gr.size());
    std::vector<int> path(gr.size());
    path[s] = 0;
    while (!q.IsEmpty()) {
        int c = q.Front();
        q.Pop();
        label[c] = true;
        for (int n : gr.neighbors(c)) {
            if (!label[n]) {
                q.Push(n);
                path[n]=path[c] + 1;
            }
        }
    }
    return path;
}

void bfs_test() {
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

std::vector<int> DFS(Graph& gr, int k) {
    Stack<int> s;
    s.Push(k);
    std::vector<bool> label(gr.size());
    std::vector<int> path(gr.size());
    path[k] = 0;
    while (!s.IsEmpty()) {
        int c = s.Top();
        s.Pop();
        label[c] = true;
        for (int n : gr.neighbors(c)) {
            if(!label[n]){
                s.Push(n);
                path[n]=path[c] + 1;
            }
        }
    }
    return path;
}

void dfs_test() {

}

int main() {
// Тест на большом графе-решётке 50 x 50 = 2500 вершин
    test_bfs();
    test_dfs();
    return 0;
}
