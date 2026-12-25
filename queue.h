#ifndef MLBB_QUEUE_H
#define MLBB_QUEUE_H

struct Minion {
    int id;
    int lane;
    int damage;
    int posisi;
};

struct NodeMinion {
    Minion info;
    NodeMinion* next;
};

// ADT Queue menggunakan singly linked list, bukan std::queue.
struct Queue {
    NodeMinion* front = nullptr;
    NodeMinion* rear = nullptr;
};

void createQueue(Queue& q);
bool isEmpty(const Queue& q);
void enqueue(Queue& q, Minion m);
bool dequeue(Queue& q, Minion& m);
void printQueue(const Queue& q);

#endif
