#include "linked_list.h"
#include <cstdlib>
#include "ds_alloc.h"
#include <iostream>

Linked_list *ll_create()
{
    Linked_list* list = (Linked_list*)ds_malloc(sizeof(Linked_list));

    if(list == NULL) return NULL;

    list->head = NULL;
    list->tail = NULL;
    list->size = 0;

    return list;
}

void ll_destroy(Linked_list *list)
{
    if(list == NULL) return;

    Node* current = list->head;

    while (current != NULL)
    {
        Node* next = current->next;
        free(current);
        current = next;
    }

    free(list);
}

bool ll_push_front(Linked_list *list, int value)
{
    if(list == NULL) return false;
    Node* new_head = (Node*)ds_malloc(sizeof(Node));

    if(new_head ==  NULL) return false;

    new_head->next = list->head;

    
    new_head->value = value;
    list->head = new_head;
    if(new_head->next == NULL) list->tail = new_head; 
    list->size++;

    return true;
}

int ll_size(const Linked_list *list)
{
    if(list == NULL) return 0;
    return list->size;
}

bool ll_is_empty(const Linked_list *list)
{
    if(list == NULL) return true;
    return list->size == 0;
}

bool ll_push_back(Linked_list *list, int value)
{
    if(list == NULL) return false;

    Node* new_node = (Node*)ds_malloc(sizeof(Node));

    if(new_node == NULL) return false;

    new_node->value = value;
    new_node->next = NULL;

    if(ll_is_empty(list)) 
    {
        list->head = new_node;
    }
    else {
        list->tail->next = new_node;
    }
    
    
    list->tail = new_node;
    list->size++;
    return true;
}

bool ll_pop_front(Linked_list *list)
{
    if(list == NULL) return false;

    if(ll_is_empty(list)) return false;

    Node* old_head = list->head;
    
    list->head = list->head->next;

    if(ll_size(list) == 1)
    {
        list->tail = NULL;
    }

    free(old_head);
    old_head = NULL;

    list->size--;

    return true;
}

bool ll_find(const Linked_list *list, int value)
{
    if(list == NULL) return false;

    Node* current = list->head; 
    while(current != NULL)
    {
        if(current->value == value) return true;
        current = current->next;
    }

    return false;
}

bool ll_remove(Linked_list *list, int value)
{
    if(list == NULL) return false;

    if(list->head == NULL) return false;
    
    if(list->head->value == value) 
    {
        ll_pop_front(list);
        return true;
    }

    Node* prev = list->head;
    Node* current = prev->next; 
    
    while(current != NULL)
    {
        if(current->value == value) {
            prev->next = current->next;
            if(current == list->tail) list->tail = prev;
            free(current);
            //free(prev); //bug to see valgrind working
            list->size--;
            return true;
        }
        prev = current;
        current = current->next;
    }

    return false;
}

void ll_clear(Linked_list *list)
{
    if(list == NULL) return;

    while(!ll_is_empty(list))
    {
        ll_pop_front(list);
    }
}

void ll_print(const Linked_list *list)
{
    if(list == NULL) return;

    for(Node* current = list->head; current != NULL; current = current->next)
    {
        std::cout << current->value << " -> ";
    }
    std::cout << "NULL\n";
}

bool ll_peek_front(const Linked_list* list, int* out)
{
    if (list == NULL || out == NULL) return false;
    if (list->head == NULL) return false;
    *out = list->head->value;
    return true;
}
