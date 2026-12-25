#include "queue.h"
#include <iostream>

// Dipakai pada saat inisialisasi antrean yang belum berisi node.
void createQueue(Queue& q) {
    q.front = nullptr;
    q.rear = nullptr;
}

bool isEmpty(const Queue& q) {
    return q.front == nullptr;
}

// Tambah node di belakang antrean (FIFO), O(1).
void enqueue(Queue& q, Minion m) {
    NodeMinion* nodeBaru = new NodeMinion{m, nullptr};

    if (isEmpty(q)) {
        q.front = nodeBaru;
    } else {
        q.rear->next = nodeBaru;
    }
    q.rear = nodeBaru;
}

// Ambil data dari depan, lalu bebaskan node yang dihapus, O(1).
bool dequeue(Queue& q, Minion& m) {
    if (isEmpty(q)) {
        return false;
    }

    NodeMinion* nodeLama = q.front;
    m = nodeLama->info;
    q.front = nodeLama->next;

    // Jika node terakhir diambil, rear tidak boleh menggantung.
    if (q.front == nullptr) {
        q.rear = nullptr;
    }

    delete nodeLama;
    return true;
}

// Traversal tanpa mengubah isi antrean, O(n).
void printQueue(const Queue& q) {
    if (isEmpty(q)) {
        std::cout << "Kosong";
    }

    for (const NodeMinion* node = q.front;
         node != nullptr;
         node = node->next) {
        std::cout << "M" << node->info.id
                  << "(DMG " << node->info.damage << ") ";
    }
    std::cout << '\n';
}
