#pragma once

struct DNode
{
    DNode* prev;
    DNode* next;
    int value;
};

struct DList
{
    DNode* head;
    DNode* tail;
    int size;
};

DList* dll_create();
void dll_destroy(DList* list);

int  dll_size(const DList* list);
bool dll_is_empty(const DList* list);

bool dll_push_front(DList* list, int value);
bool dll_push_back(DList* list, int value);
bool dll_pop_front(DList* list);
bool dll_pop_back(DList* list);

bool dll_find(const DList* list, int value);
bool dll_remove(DList* list, int value);   // retire la première occurrence
void dll_clear(DList* list);

void dll_print(const DList* list);
void dll_print_reverse(const DList* list);