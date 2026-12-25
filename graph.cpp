#include "graph.h"
#include <iostream>

void createGraph(Graph& g) {
    g = Graph{};
}

void addVertex(Graph& g, Lokasi v) {
    g.vertex[v.id] = v;
}

// Edge berarah: hanya koneksi asal ke tujuan yang diaktifkan.
void addEdge(Graph& g, int asal, int tujuan) {
    g.edge[asal][tujuan] = true;
}

// Mengakses satu sel matriks: O(1).
bool isAdjacent(const Graph& g, int asal, int tujuan) {
    return asal >= 0 && asal < 5 &&
           tujuan >= 0 && tujuan < 5 &&
           g.edge[asal][tujuan];
}

void updateHP(Graph& g, int id, int damage) {
    int& hp = g.vertex[id].hp;
    hp = damage >= hp ? 0 : hp - damage;
}

// Traversal vertex dan seluruh matriks: O(V^2).
void printGraph(const Graph& g) {
    for (int i = 0; i < 5; i++) {
        std::cout << g.vertex[i].nama
                  << " (HP " << g.vertex[i].hp << ") -> ";

        for (int j = 0; j < 5; j++) {
            if (g.edge[i][j]) {
                std::cout << g.vertex[j].nama << " ";
            }
        }
        std::cout << '\n';
    }
}
