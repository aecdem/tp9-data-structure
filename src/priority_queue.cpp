#include "priority_queue.h"
#include "ds_alloc.h"
#include <cstdlib>

// ---------- fonctions internes ----------

// a doit-il sortir avant b ? Priorité plus haute, ou même priorité mais arrivé avant.
static bool comes_before(const PQItem* a, const PQItem* b)
{
    if (a->priority != b->priority) return a->priority > b->priority;
    return a->seq < b->seq;
}

static void swap_items(PQItem* a, PQItem* b)
{
    PQItem tmp = *a;
    *a = *b;
    *b = tmp;
}

static void sift_up(PriorityQueue* pq, int i)
{
    while (i > 0)
    {
        int parent = (i - 1) / 2;
        if (!comes_before(&pq->items[i], &pq->items[parent])) break;
        swap_items(&pq->items[i], &pq->items[parent]);
        i = parent;
    }
}

static void sift_down(PriorityQueue* pq, int i)
{
    while (true)
    {
        int left = 2 * i + 1;
        int right = 2 * i + 2;
        int best = i;

        if (left < pq->size && comes_before(&pq->items[left], &pq->items[best])) best = left;
        if (right < pq->size && comes_before(&pq->items[right], &pq->items[best])) best = right;
        if (best == i) break;

        swap_items(&pq->items[i], &pq->items[best]);
        i = best;
    }
}

static bool grow(PriorityQueue* pq)
{
    int new_capacity = pq->capacity * 2;
    PQItem* new_items = (PQItem*)ds_realloc(pq->items, new_capacity * sizeof(PQItem));
    if (new_items == NULL) return false;   // l'ancien tableau reste valide

    pq->items = new_items;
    pq->capacity = new_capacity;
    return true;
}

// ---------- API publique ----------

PriorityQueue* pq_create()
{
    PriorityQueue* pq = (PriorityQueue*)ds_malloc(sizeof(PriorityQueue));
    if (pq == NULL) return NULL;

    pq->items = (PQItem*)ds_malloc(PQ_INITIAL_CAPACITY * sizeof(PQItem));
    if (pq->items == NULL)
    {
        free(pq);   // la 2e allocation a échoué : on libère la 1re
        return NULL;
    }
    pq->size = 0;
    pq->capacity = PQ_INITIAL_CAPACITY;
    pq->next_seq = 0;
    return pq;
}

void pq_destroy(PriorityQueue* pq)
{
    if (pq == NULL) return;
    free(pq->items);
    free(pq);
}

bool pq_push(PriorityQueue* pq, int value, int priority)
{
    if (pq == NULL) return false;
    if (pq->size == pq->capacity && !grow(pq)) return false;

    PQItem* item = &pq->items[pq->size];
    item->value = value;
    item->priority = priority;
    item->seq = pq->next_seq++;

    sift_up(pq, pq->size);
    pq->size++;
    return true;
}

bool pq_pop(PriorityQueue* pq, int* value, int* priority)
{
    if (pq == NULL || pq->size == 0) return false;

    if (value != NULL) *value = pq->items[0].value;
    if (priority != NULL) *priority = pq->items[0].priority;

    pq->size--;
    pq->items[0] = pq->items[pq->size];
    sift_down(pq, 0);
    return true;
}

bool pq_peek(const PriorityQueue* pq, int* value, int* priority)
{
    if (pq == NULL || pq->size == 0) return false;
    if (value != NULL) *value = pq->items[0].value;
    if (priority != NULL) *priority = pq->items[0].priority;
    return true;
}

int pq_size(const PriorityQueue* pq)
{
    if (pq == NULL) return 0;
    return pq->size;
}

bool pq_is_empty(const PriorityQueue* pq)
{
    if (pq == NULL) return true;
    return pq->size == 0;
}

void pq_clear(PriorityQueue* pq)
{
    if (pq == NULL) return;
    pq->size = 0;
}
