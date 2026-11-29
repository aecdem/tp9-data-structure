#include "stack.h"
#include "ds_alloc.h"
#include <cstdlib>

Stack* stack_create()
{
    Stack* stack = (Stack*)ds_malloc(sizeof(Stack));
    if (stack == NULL) return NULL;

    stack->list = ll_create();
    if (stack->list == NULL)
    {
        free(stack);   // la 2e allocation a échoué : on libère la 1re, sinon fuite
        return NULL;
    }
    return stack;
}

void stack_destroy(Stack* stack)
{
    if (stack == NULL) return;
    ll_destroy(stack->list);
    free(stack);
}

bool stack_push(Stack* stack, int value)
{
    if (stack == NULL) return false;
    return ll_push_front(stack->list, value);
}

bool stack_pop(Stack* stack, int* out)
{
    if (stack == NULL) return false;
    if (out != NULL && !ll_peek_front(stack->list, out)) return false;
    return ll_pop_front(stack->list);
}

bool stack_peek(const Stack* stack, int* out)
{
    if (stack == NULL) return false;
    return ll_peek_front(stack->list, out);
}

int stack_size(const Stack* stack)
{
    if (stack == NULL) return 0;
    return ll_size(stack->list);
}

bool stack_is_empty(const Stack* stack)
{
    if (stack == NULL) return true;
    return ll_is_empty(stack->list);
}

void stack_clear(Stack* stack)
{
    if (stack == NULL) return;
    ll_clear(stack->list);
}