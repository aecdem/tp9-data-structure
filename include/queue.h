#pragma once
#include "linked_list.h"

// Queue (FIFO) construite par composition sur la linked list :
// on ajoute en queue de liste (ll_push_back, O(1) grâce à tail)
// et on retire en tête (ll_pop_front, O(1)).
struct Queue
{
    Linked_list* list;
};

Queue* queue_create();
void queue_destroy(Queue* queue);

bool queue_enqueue(Queue* queue, int value);
bool queue_dequeue(Queue* queue, int* out);         // retire le premier élément et l'écrit dans *out (out peut être NULL)
bool queue_peek(const Queue* queue, int* out);      // lit le premier élément sans le retirer

int  queue_size(const Queue* queue);
bool queue_is_empty(const Queue* queue);
void queue_clear(Queue* queue);