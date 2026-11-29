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
