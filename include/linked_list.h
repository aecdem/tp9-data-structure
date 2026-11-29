#pragma once


struct Node
{
    Node* next;
    int value;
};


struct Linked_list
{
    Node* head;
    Node* tail;
    int size;
};

Linked_list* ll_create();

void ll_destroy(Linked_list* list);

bool ll_push_front(Linked_list* list, int value);

int ll_size(const Linked_list* list);

bool ll_is_empty(const Linked_list* list);

bool ll_push_back(Linked_list* list, int value);

bool ll_pop_front(Linked_list* list);

bool ll_find(const Linked_list* list, int value);

bool ll_remove(Linked_list* list, int value);

void ll_clear(Linked_list* list);

void ll_print(const Linked_list* list);

bool ll_peek_front(const Linked_list* list, int* out); 