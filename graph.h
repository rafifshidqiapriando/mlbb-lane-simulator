#ifndef MLBB_GRAPH_H
#define MLBB_GRAPH_H

#include <string>

// Satu vertex merepresentasikan lokasi base atau turret.
struct Lokasi {
    int id;
    std::string nama;
    std::string jenis;
    int lane;
    int hp;
};

// Matriks ketetanggaan untuk lima vertex (B0, T1, T2, T3, B1).
struct Graph {
    Lokasi vertex[5];
    bool edge[5][5]{};
};

void createGraph(Graph& g);
void addVertex(Graph& g, Lokasi v);
void addEdge(Graph& g, int asal, int tujuan);
bool isAdjacent(const Graph& g, int asal, int tujuan);
void updateHP(Graph& g, int id, int damage);
void printGraph(const Graph& g);

#endif
