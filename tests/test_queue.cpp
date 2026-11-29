#include <gtest/gtest.h>
#include "queue.h"
#include <cstdlib>
#include "ds_alloc.h"

// La logique des nœuds est déjà couverte par les tests de la linked list :
// ici, on teste le comportement de la queue (ordre FIFO, peek, cas limites).

TEST(Queue, CreateReturnEmptyQueue)
{
    Queue* queue = queue_create();
    ASSERT_NE(queue, nullptr);

    EXPECT_TRUE(queue_is_empty(queue));
    EXPECT_EQ(queue_size(queue), 0);

    queue_destroy(queue);
}

TEST(Queue, CreateMallocFails)
{
    ds_malloc_fail_after(0);                 // la 1re allocation (Queue) échoue
    EXPECT_EQ(queue_create(), nullptr);
    ds_malloc_reset();
}

TEST(Queue, CreateSecondMallocFails)
{
    ds_malloc_fail_after(1);                 // Queue réussit, la liste interne échoue
    EXPECT_EQ(queue_create(), nullptr);      // et la Queue doit être libérée (Valgrind : 0 fuite)
    ds_malloc_reset();
}

TEST(Queue, DestroyNullDoesNothing)
{
    queue_destroy(NULL);
    SUCCEED();
}

TEST(Queue, EnqueueDequeueFifoOrder)
{
    Queue* queue = queue_create();
    ASSERT_NE(queue, nullptr);

    EXPECT_TRUE(queue_enqueue(queue, 1));
    EXPECT_TRUE(queue_enqueue(queue, 2));
    EXPECT_TRUE(queue_enqueue(queue, 3));
    EXPECT_EQ(queue_size(queue), 3);

    int value = 0;
    EXPECT_TRUE(queue_dequeue(queue, &value)); EXPECT_EQ(value, 1);   // premier entré, premier sorti
    EXPECT_TRUE(queue_dequeue(queue, &value)); EXPECT_EQ(value, 2);
    EXPECT_TRUE(queue_dequeue(queue, &value)); EXPECT_EQ(value, 3);
    EXPECT_TRUE(queue_is_empty(queue));

    queue_destroy(queue);
}

TEST(Queue, InterleavedEnqueueDequeue)
{
    Queue* queue = queue_create();
    ASSERT_NE(queue, nullptr);

    int value = 0;
    EXPECT_TRUE(queue_enqueue(queue, 1));
    EXPECT_TRUE(queue_enqueue(queue, 2));
    EXPECT_TRUE(queue_dequeue(queue, &value)); EXPECT_EQ(value, 1);
    EXPECT_TRUE(queue_enqueue(queue, 3));      // ajouté derrière 2
    EXPECT_TRUE(queue_dequeue(queue, &value)); EXPECT_EQ(value, 2);
    EXPECT_TRUE(queue_dequeue(queue, &value)); EXPECT_EQ(value, 3);
    EXPECT_TRUE(queue_is_empty(queue));

    EXPECT_TRUE(queue_enqueue(queue, 4));      // la queue vidée reste utilisable (tail remis à NULL)
    EXPECT_TRUE(queue_peek(queue, &value));
    EXPECT_EQ(value, 4);

    queue_destroy(queue);
}

TEST(Queue, PeekDoesNotRemove)
{
    Queue* queue = queue_create();
    ASSERT_NE(queue, nullptr);

    EXPECT_TRUE(queue_enqueue(queue, 1));
    EXPECT_TRUE(queue_enqueue(queue, 2));

    int value = 0;
    EXPECT_TRUE(queue_peek(queue, &value));
    EXPECT_EQ(value, 1);
    EXPECT_TRUE(queue_peek(queue, &value));  // deux peek de suite : même valeur
    EXPECT_EQ(value, 1);
    EXPECT_EQ(queue_size(queue), 2);

    queue_destroy(queue);
}

TEST(Queue, DequeueWithNullOutStillRemoves)
{
    Queue* queue = queue_create();
    ASSERT_NE(queue, nullptr);

    EXPECT_TRUE(queue_enqueue(queue, 1));
    EXPECT_TRUE(queue_enqueue(queue, 2));
    EXPECT_TRUE(queue_dequeue(queue, NULL));  // on retire sans récupérer la valeur

    int value = 0;
    EXPECT_TRUE(queue_peek(queue, &value));
    EXPECT_EQ(value, 2);

    queue_destroy(queue);
}

TEST(Queue, DequeueAndPeekOnEmptyQueue)
{
    Queue* queue = queue_create();
    ASSERT_NE(queue, nullptr);

    int value = -1;
    EXPECT_FALSE(queue_dequeue(queue, &value));
    EXPECT_FALSE(queue_peek(queue, &value));
    EXPECT_EQ(value, -1);                     // out non modifié en cas d'échec

    queue_destroy(queue);
}

TEST(Queue, OperationsOnNull)
{
    int value = 0;
    EXPECT_FALSE(queue_enqueue(NULL, 1));
    EXPECT_FALSE(queue_dequeue(NULL, &value));
    EXPECT_FALSE(queue_peek(NULL, &value));
    EXPECT_EQ(queue_size(NULL), 0);
    EXPECT_TRUE(queue_is_empty(NULL));
    queue_clear(NULL);
}

TEST(Queue, EnqueueMallocFails)
{
    Queue* queue = queue_create();
    ASSERT_NE(queue, nullptr);
    EXPECT_TRUE(queue_enqueue(queue, 1));

    ds_malloc_fail_after(0);
    EXPECT_FALSE(queue_enqueue(queue, 2));
    ds_malloc_reset();

    int value = 0;
    EXPECT_EQ(queue_size(queue), 1);          // queue intacte
    EXPECT_TRUE(queue_peek(queue, &value));
    EXPECT_EQ(value, 1);
    EXPECT_TRUE(queue_enqueue(queue, 2));     // de nouveau utilisable

    queue_destroy(queue);
}

TEST(Queue, ClearThenReuse)
{
    Queue* queue = queue_create();
    ASSERT_NE(queue, nullptr);

    EXPECT_TRUE(queue_enqueue(queue, 1));
    EXPECT_TRUE(queue_enqueue(queue, 2));

    queue_clear(queue);
    EXPECT_TRUE(queue_is_empty(queue));
    EXPECT_EQ(queue_size(queue), 0);

    EXPECT_TRUE(queue_enqueue(queue, 7));
    int value = 0;
    EXPECT_TRUE(queue_dequeue(queue, &value));
    EXPECT_EQ(value, 7);
    EXPECT_TRUE(queue_is_empty(queue));

    queue_destroy(queue);
}

TEST(Queue, StressRandomOperations)
{
    Queue* queue = queue_create();
    ASSERT_NE(queue, nullptr);

    // Modèle de référence : un tableau avec un indice de début et un indice de fin.
    // Chaque dequeue doit renvoyer exactement la valeur au début du modèle.
    static int model[10000];
    int front = 0, back = 0;

    srand(42);
    for (int i = 0; i < 10000; i++)
    {
        int op = rand() % 3;      // 0 enqueue, 1 dequeue, 2 peek
        int value = rand() % 100;

        if (op == 0)
        {
            ASSERT_TRUE(queue_enqueue(queue, value));
            model[back++] = value;
        }
        else if (op == 1)
        {
            int out = -1;
            bool ok = queue_dequeue(queue, &out);
            ASSERT_EQ(ok, back > front);
            if (ok) { ASSERT_EQ(out, model[front]); front++; }
        }
        else
        {
            int out = -1;
            bool ok = queue_peek(queue, &out);
            ASSERT_EQ(ok, back > front);
            if (ok) { ASSERT_EQ(out, model[front]); }
        }
    }

    EXPECT_EQ(queue_size(queue), back - front);

    queue_clear(queue);
    EXPECT_TRUE(queue_is_empty(queue));

    queue_destroy(queue);
}