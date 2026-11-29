#pragma once

#define PQ_INITIAL_CAPACITY 4

// Priority queue : chaque élément porte une valeur ET une priorité.
// Implémentée par un max-heap (même rangement en tableau que Heap),
// ordonné par priorité ; à priorité égale, le plus ancien sort en premier (FIFO).
struct PQItem
{
    int value;
    int priority;
    unsigned long seq;   // numéro d'arrivée, pour départager les priorités égales
};

struct PriorityQueue
{
    PQItem* items;
    int size;
    int capacity;
    unsigned long next_seq;
};

PriorityQueue* pq_create();
void pq_destroy(PriorityQueue* pq);

bool pq_push(PriorityQueue* pq, int value, int priority);           // O(log n)
bool pq_pop(PriorityQueue* pq, int* value, int* priority);          // retire le plus prioritaire (pointeurs NULL acceptés)
bool pq_peek(const PriorityQueue* pq, int* value, int* priority);   // lit le plus prioritaire sans le retirer

int  pq_size(const PriorityQueue* pq);
bool pq_is_empty(const PriorityQueue* pq);
void pq_clear(PriorityQueue* pq);