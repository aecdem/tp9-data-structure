#include "queue.h"
#include "ds_alloc.h"
#include <cstdlib>

Queue* queue_create()
{
    Queue* queue = (Queue*)ds_malloc(sizeof(Queue));
    if (queue == NULL) return NULL;

    queue->list = ll_create();
    if (queue->list == NULL)
    {
        free(queue);   // la 2e allocation a échoué : on libère la 1re, sinon fuite
        return NULL;
    }
    return queue;
}

void queue_destroy(Queue* queue)
{
    if (queue == NULL) return;
    ll_destroy(queue->list);
    free(queue);
}

bool queue_enqueue(Queue* queue, int value)
{
    if (queue == NULL) return false;
    return ll_push_back(queue->list, value);
}

bool queue_dequeue(Queue* queue, int* out)
{
    if (queue == NULL) return false;
    if (out != NULL && !ll_peek_front(queue->list, out)) return false;
    return ll_pop_front(queue->list);
}

bool queue_peek(const Queue* queue, int* out)
{
    if (queue == NULL) return false;
    return ll_peek_front(queue->list, out);
}

int queue_size(const Queue* queue)
{
    if (queue == NULL) return 0;
    return ll_size(queue->list);
}

bool queue_is_empty(const Queue* queue)
{
    if (queue == NULL) return true;
    return ll_is_empty(queue->list);
}

void queue_clear(Queue* queue)
{
    if (queue == NULL) return;
    ll_clear(queue->list);
}