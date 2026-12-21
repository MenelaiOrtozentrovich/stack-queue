#include <iostream>
#include <vector>
#include "graph.h"
#include "queue.h"

std::vector<int> BFS(Graph& gr, int s) {
    Queue<int> q;
    q.push(s);
    std::vector<bool> label(gr.size());
    std::vector<int> path(gr.size());
    path[s] = 0;
    while (!q.empty()) {
        int c = q.top();
        q.pop();
        label[c] = true;
        for (int n : gr.neighbors(c)) {
            if(!label[n]){
                q.push(n);
                path[n]=path[c] + 1;
            }
        }
    }
    return path;
}


int main() {

}
