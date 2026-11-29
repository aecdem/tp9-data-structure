#pragma once
#include "linked_list.h"

// Stack (LIFO) construite par composition sur la linked list :
// le sommet de la stack est la tête de la liste (push/pop en O(1)).
struct Stack
{
    Linked_list* list;
};

Stack* stack_create();
void stack_destroy(Stack* stack);

bool stack_push(Stack* stack, int value);
bool stack_pop(Stack* stack, int* out);         // retire le sommet et l'écrit dans *out (out peut être NULL)
bool stack_peek(const Stack* stack, int* out);  // lit le sommet sans le retirer

int  stack_size(const Stack* stack);
bool stack_is_empty(const Stack* stack);
void stack_clear(Stack* stack);