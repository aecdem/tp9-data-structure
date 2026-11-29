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
