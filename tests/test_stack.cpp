#include <gtest/gtest.h>
#include "stack.h"
#include <cstdlib>
#include "ds_alloc.h"

// La logique des nœuds est déjà couverte par les tests de la linked list :
// ici, on teste le comportement de la stack (ordre LIFO, peek, cas limites).

TEST(Stack, CreateReturnEmptyStack)
{
    Stack* stack = stack_create();
    ASSERT_NE(stack, nullptr);

    EXPECT_TRUE(stack_is_empty(stack));
    EXPECT_EQ(stack_size(stack), 0);

    stack_destroy(stack);
}

TEST(Stack, CreateMallocFails)
{
    ds_malloc_fail_after(0);                 // la 1re allocation (Stack) échoue
    EXPECT_EQ(stack_create(), nullptr);
    ds_malloc_reset();
}

TEST(Stack, CreateSecondMallocFails)
{
    ds_malloc_fail_after(1);                 // Stack réussit, la liste interne échoue
    EXPECT_EQ(stack_create(), nullptr);      // et la Stack doit être libérée (Valgrind : 0 fuite)
    ds_malloc_reset();
}

TEST(Stack, DestroyNullDoesNothing)
{
    stack_destroy(NULL);
    SUCCEED();
}

TEST(Stack, PushPopLifoOrder)
{
    Stack* stack = stack_create();
    ASSERT_NE(stack, nullptr);

    EXPECT_TRUE(stack_push(stack, 1));
    EXPECT_TRUE(stack_push(stack, 2));
    EXPECT_TRUE(stack_push(stack, 3));
    EXPECT_EQ(stack_size(stack), 3);

    int value = 0;
    EXPECT_TRUE(stack_pop(stack, &value)); EXPECT_EQ(value, 3);   // dernier entré, premier sorti
    EXPECT_TRUE(stack_pop(stack, &value)); EXPECT_EQ(value, 2);
    EXPECT_TRUE(stack_pop(stack, &value)); EXPECT_EQ(value, 1);
    EXPECT_TRUE(stack_is_empty(stack));

    stack_destroy(stack);
}

TEST(Stack, PeekDoesNotRemove)
{
    Stack* stack = stack_create();
    ASSERT_NE(stack, nullptr);

    EXPECT_TRUE(stack_push(stack, 1));
    EXPECT_TRUE(stack_push(stack, 2));

    int value = 0;
    EXPECT_TRUE(stack_peek(stack, &value));
    EXPECT_EQ(value, 2);
    EXPECT_TRUE(stack_peek(stack, &value));  // deux peek de suite : même valeur
    EXPECT_EQ(value, 2);
    EXPECT_EQ(stack_size(stack), 2);

    stack_destroy(stack);
}

TEST(Stack, PopWithNullOutStillRemoves)
{
    Stack* stack = stack_create();
    ASSERT_NE(stack, nullptr);

    EXPECT_TRUE(stack_push(stack, 1));
    EXPECT_TRUE(stack_push(stack, 2));
    EXPECT_TRUE(stack_pop(stack, NULL));     // on retire sans récupérer la valeur

    int value = 0;
    EXPECT_TRUE(stack_peek(stack, &value));
    EXPECT_EQ(value, 1);

    stack_destroy(stack);
}

TEST(Stack, PopAndPeekOnEmptyStack)
{
    Stack* stack = stack_create();
    ASSERT_NE(stack, nullptr);

    int value = -1;
    EXPECT_FALSE(stack_pop(stack, &value));
    EXPECT_FALSE(stack_peek(stack, &value));
    EXPECT_EQ(value, -1);                    // out non modifié en cas d'échec

    stack_destroy(stack);
}

TEST(Stack, OperationsOnNull)
{
    int value = 0;
    EXPECT_FALSE(stack_push(NULL, 1));
    EXPECT_FALSE(stack_pop(NULL, &value));
    EXPECT_FALSE(stack_peek(NULL, &value));
    EXPECT_EQ(stack_size(NULL), 0);
    EXPECT_TRUE(stack_is_empty(NULL));
    stack_clear(NULL);
}

TEST(Stack, PushMallocFails)
{
    Stack* stack = stack_create();
    ASSERT_NE(stack, nullptr);
    EXPECT_TRUE(stack_push(stack, 1));

    ds_malloc_fail_after(0);
    EXPECT_FALSE(stack_push(stack, 2));
    ds_malloc_reset();

    int value = 0;
    EXPECT_EQ(stack_size(stack), 1);         // stack intacte
    EXPECT_TRUE(stack_peek(stack, &value));
    EXPECT_EQ(value, 1);
    EXPECT_TRUE(stack_push(stack, 2));       // de nouveau utilisable

    stack_destroy(stack);
}

TEST(Stack, ClearThenReuse)
{
    Stack* stack = stack_create();
    ASSERT_NE(stack, nullptr);

    EXPECT_TRUE(stack_push(stack, 1));
    EXPECT_TRUE(stack_push(stack, 2));

    stack_clear(stack);
    EXPECT_TRUE(stack_is_empty(stack));
    EXPECT_EQ(stack_size(stack), 0);

    EXPECT_TRUE(stack_push(stack, 7));
    int value = 0;
    EXPECT_TRUE(stack_pop(stack, &value));
    EXPECT_EQ(value, 7);
    EXPECT_TRUE(stack_is_empty(stack));

    stack_destroy(stack);
}

TEST(Stack, StressRandomOperations)
{
    Stack* stack = stack_create();
    ASSERT_NE(stack, nullptr);

    // Modèle de référence : un tableau qui joue le rôle de stack.
    // Chaque pop doit renvoyer exactement la valeur au sommet du modèle.
    static int model[10000];
    int top = 0;

    srand(42);
    for (int i = 0; i < 10000; i++)
    {
        int op = rand() % 3;      // 0 push, 1 pop, 2 peek
        int value = rand() % 100;

        if (op == 0)
        {
            ASSERT_TRUE(stack_push(stack, value));
            model[top++] = value;
        }
        else if (op == 1)
        {
            int out = -1;
            bool ok = stack_pop(stack, &out);
            ASSERT_EQ(ok, top > 0);
            if (ok) { ASSERT_EQ(out, model[top - 1]); top--; }
        }
        else
        {
            int out = -1;
            bool ok = stack_peek(stack, &out);
            ASSERT_EQ(ok, top > 0);
            if (ok) { ASSERT_EQ(out, model[top - 1]); }
        }
    }

    EXPECT_EQ(stack_size(stack), top);

    stack_clear(stack);
    EXPECT_TRUE(stack_is_empty(stack));

    stack_destroy(stack);
}