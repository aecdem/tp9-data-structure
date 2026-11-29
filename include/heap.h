#pragma once

#define HEAP_INITIAL_CAPACITY 4

struct Heap
{
    int* data;      // Table allowed on the heap
    int size;       // number of elemnts used
    int capacity;   // number of reserved places
};

Heap* heap_create();
void heap_destroy(Heap* heap);

bool heap_push(Heap* heap, int value);
bool heap_pop(Heap* heap, int* out);
bool heap_peek(const Heap* heap, int* out);

int  heap_size(const Heap* heap);
bool heap_is_empty(const Heap* heap);
void heap_clear(Heap* heap);
void heap_print(const Heap* heap);