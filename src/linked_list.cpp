#include "linked_list.h"
#include <cstdlib>

Linked_list *ll_create()
{
    Linked_list* list = (Linked_list*)malloc(sizeof(Linked_list));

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
    Node* new_head = (Node*)malloc(sizeof(Node));

    if(new_head ==  NULL) return false;

    new_head->next = list->head;

    
    new_head->value = value;
    list->head = new_head;
    if(new_head->next == NULL) list->tail = new_head; 
    list->size++;

    return true;
}

int ll_size(Linked_list *list)
{
    if(list == NULL) return 0;
    return list->size;
}

bool ll_is_empty(Linked_list *list)
{
    if(list == NULL) return true;
    return list->size == 0;
}

bool ll_push_back(Linked_list *list, int value)
{
    if(list == NULL) return false;

    Node* new_node = (Node*)malloc(sizeof(Node));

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
