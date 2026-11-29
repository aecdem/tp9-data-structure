#include "doubly_linked_list.h"
#include "ds_alloc.h"
#include <cstdlib>
#include <iostream>

DList* dll_create()
{
    DList* list = (DList*)ds_malloc(sizeof(DList));
    if (list == NULL) return NULL;

    list->head = NULL;
    list->tail = NULL;
    list->size = 0;
    return list;
}

void dll_destroy(DList* list)
{
    if (list == NULL) return;

    DNode* current = list->head;
    while (current != NULL)
    {
        DNode* next = current->next;
        free(current);
        current = next;
    }
    free(list);
}

int dll_size(const DList* list)
{
    if (list == NULL) return 0;
    return list->size;
}

bool dll_is_empty(const DList* list)
{
    if (list == NULL) return true;
    return list->size == 0;
}

bool dll_push_front(DList* list, int value)
{
    if (list == NULL) return false;

    DNode* new_head = (DNode*)ds_malloc(sizeof(DNode));
    if (new_head == NULL) return false;

    new_head->value = value;
    new_head->prev = NULL;
    new_head->next = list->head;

    if (list->head != NULL)
        list->head->prev = new_head;
    else
        list->tail = new_head;

    list->head = new_head;
    list->size++;
    return true;
}

bool dll_push_back(DList* list, int value)
{
    if (list == NULL) return false;

    DNode* new_node = (DNode*)ds_malloc(sizeof(DNode));
    if (new_node == NULL) return false;

    new_node->value = value;
    new_node->next = NULL; 
    new_node->prev = list->tail;

    if (list->tail != NULL)
        list->tail->next = new_node;
    else
        list->head = new_node;

    list->tail = new_node;
    list->size++;
    return true;
}

bool dll_pop_front(DList* list)
{
    if (list == NULL) return false;
    if (dll_is_empty(list)) return false;

    DNode* old_head = list->head;
    list->head = old_head->next;

    if (list->head != NULL)
        list->head->prev = NULL;
    else
        list->tail = NULL;

    free(old_head);
    list->size--;
    return true;
}

bool dll_pop_back(DList* list)
{
    if (list == NULL) return false;
    if (dll_is_empty(list)) return false;

    DNode* old_tail = list->tail;
    list->tail = old_tail->prev;

    if (list->tail != NULL)
        list->tail->next = NULL;
    else
        list->head = NULL;

    free(old_tail);
    list->size--;
    return true;
}

bool dll_find(const DList* list, int value)
{
    if (list == NULL) return false;

    for (DNode* current = list->head; current != NULL; current = current->next)
        if (current->value == value) return true;

    return false;
}

bool dll_remove(DList* list, int value)
{
    if (list == NULL) return false;

    DNode* current = list->head;
    while (current != NULL && current->value != value)
        current = current->next;

    if (current == NULL) return false;

    // côté gauche
    if (current->prev != NULL) current->prev->next = current->next;
    else list->head = current->next;

    // côté droit
    if (current->next != NULL) current->next->prev = current->prev;
    else                       list->tail = current->prev;

    free(current);
    list->size--;
    return true;
}

void dll_clear(DList* list)
{
    if (list == NULL) return;
    while (!dll_is_empty(list))
        dll_pop_front(list);
}

void dll_print(const DList* list)
{
    if (list == NULL) return;
    for (DNode* current = list->head; current != NULL; current = current->next)
        std::cout << current->value << " <-> ";
    std::cout << "NULL\n";
}

void dll_print_reverse(const DList* list)
{
    if (list == NULL) return;
    for (DNode* current = list->tail; current != NULL; current = current->prev)
        std::cout << current->value << " <-> ";
    std::cout << "NULL\n";
}