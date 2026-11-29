#include "heap.h"
#include "ds_alloc.h"
#include <cstdlib>
#include <iostream>

static void swap_values(int* a, int* b)
{
    int tmp = *a;
    *a = *b;
    *b = tmp;
}

static void sift_up(Heap* heap, int i)
{
    while (i > 0)
    {
        int parent = (i - 1) / 2;
        if (heap->data[i] <= heap->data[parent]) break;
        swap_values(&heap->data[i], &heap->data[parent]);
        i = parent;
    }
}

static void sift_down(Heap* heap, int i)
{
    while (true)
    {
        int left = 2 * i + 1;
        int right = 2 * i + 2;
        int largest = i;

        if (left < heap->size && heap->data[left] > heap->data[largest]) largest = left;
        if (right < heap->size && heap->data[right] > heap->data[largest]) largest = right;
        if (largest == i) break; 

        swap_values(&heap->data[i], &heap->data[largest]);
        i = largest;
    }
}

static bool grow(Heap* heap)
{
    int new_capacity = heap->capacity * 2;
    int* new_data = (int*)ds_realloc(heap->data, new_capacity * sizeof(int));
    if (new_data == NULL) return false;

    heap->data = new_data;
    heap->capacity = new_capacity;
    return true;
}

// ---------- API publique ----------

Heap* heap_create()
{
    Heap* heap = (Heap*)ds_malloc(sizeof(Heap));
    if (heap == NULL) return NULL;

    heap->data = (int*)ds_malloc(HEAP_INITIAL_CAPACITY * sizeof(int));
    if (heap->data == NULL)
    {
        free(heap); 
        return NULL;
    }
    heap->size = 0;
    heap->capacity = HEAP_INITIAL_CAPACITY;
    return heap;
}

void heap_destroy(Heap* heap)
{
    if (heap == NULL) return;
    free(heap->data);
    free(heap);
}

bool heap_push(Heap* heap, int value)
{
    if (heap == NULL) return false;
    if (heap->size == heap->capacity && !grow(heap)) return false;

    heap->data[heap->size] = value;
    sift_up(heap, heap->size);
    heap->size++;
    return true;
}

bool heap_pop(Heap* heap, int* out)
{
    if (heap == NULL || heap->size == 0) return false;

    if (out != NULL) *out = heap->data[0];
    heap->size--;
    heap->data[0] = heap->data[heap->size];
    sift_down(heap, 0);
    return true;
}

bool heap_peek(const Heap* heap, int* out)
{
    if (heap == NULL || out == NULL || heap->size == 0) return false;
    *out = heap->data[0];
    return true;
}

int heap_size(const Heap* heap)
{
    if (heap == NULL) return 0;
    return heap->size;
}

bool heap_is_empty(const Heap* heap)
{
    if (heap == NULL) return true;
    return heap->size == 0;
}

void heap_clear(Heap* heap)
{
    if (heap == NULL) return;
    heap->size = 0;
}

void heap_print(const Heap* heap)
{
    if (heap == NULL) return;
    std::cout << "[";
    for (int i = 0; i < heap->size; i++)
        std::cout << heap->data[i] << (i + 1 < heap->size ? ", " : "");
    std::cout << "]\n";
}