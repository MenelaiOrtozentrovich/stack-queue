#pragma once
#include <stdexcept>
#include <vector>

class Graph {
    std::vector<int> matrix; // плоская матрица смежности n x n
    int n;

public:
    explicit Graph(int vertices) : matrix(vertices * vertices, 0), n(vertices) {
        if (vertices < 0) {
            throw std::invalid_argument("Graph: negative vertex count");
        }
    }

    int size() const noexcept { return n; }

    void add_edge(int u, int v, bool directed = false) {
        if (u < 0 || u >= n || v < 0 || v >= n) {
            throw std::out_of_range("Graph::add_edge(): vertex out of range");
        }
        matrix[u * n + v] = 1;
        if (!directed) {
            matrix[v * n + u] = 1;
        }
    }

    bool has_edge(int u, int v) const {
        return matrix[u * n + v] != 0;
    }

    std::vector<int> neighbors(int u) const {
        if (u < 0 || u >= n) {
            throw std::out_of_range("Graph::neighbors(): vertex out of range");
        }
        std::vector<int> result;
        int row_offset = u * n;
        for (int v = 0; v < n; ++v) {
            if (matrix[row_offset + v] != 0) {
                result.push_back(v);
            }
        }
        return result;
    }
};
