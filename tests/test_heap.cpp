#include <gtest/gtest.h>
#include "heap.h"
#include <cstdlib>
#include "ds_alloc.h"

// Vérifie l'invariant du max-heap : chaque parent est >= à ses enfants.
static void ExpectHeapProperty(const Heap* heap)
{
    ASSERT_LE(heap->size, heap->capacity);
    for (int i = 1; i < heap->size; i++)
    {
        int parent = (i - 1) / 2;
        EXPECT_GE(heap->data[parent], heap->data[i]) << "violation à l'indice " << i;
    }
}

TEST(Heap, CreateReturnEmptyHeap)
{
    Heap* heap = heap_create();
    ASSERT_NE(heap, nullptr);

    EXPECT_TRUE(heap_is_empty(heap));
    EXPECT_EQ(heap_size(heap), 0);
    EXPECT_EQ(heap->capacity, HEAP_INITIAL_CAPACITY);
    EXPECT_NE(heap->data, nullptr);

    heap_destroy(heap);
}

TEST(Heap, CreateMallocFails)
{
    ds_malloc_fail_after(0);                 // l'allocation de la Heap échoue
    EXPECT_EQ(heap_create(), nullptr);
    ds_malloc_reset();
}

TEST(Heap, CreateSecondMallocFails)
{
    ds_malloc_fail_after(1);                 // Heap réussit, le tableau échoue
    EXPECT_EQ(heap_create(), nullptr);       // et la Heap doit être libérée (Valgrind : 0 fuite)
    ds_malloc_reset();
}

TEST(Heap, DestroyNullDoesNothing)
{
    heap_destroy(NULL);
    SUCCEED();
}

TEST(Heap, PushKeepsMaxAtRoot)
{
    Heap* heap = heap_create();
    ASSERT_NE(heap, nullptr);

    int value = 0;
    EXPECT_TRUE(heap_push(heap, 5));
    EXPECT_TRUE(heap_peek(heap, &value)); EXPECT_EQ(value, 5);
    EXPECT_TRUE(heap_push(heap, 3));
    EXPECT_TRUE(heap_peek(heap, &value)); EXPECT_EQ(value, 5);   // 3 < 5 : la racine ne change pas
    EXPECT_TRUE(heap_push(heap, 8));
    EXPECT_TRUE(heap_peek(heap, &value)); EXPECT_EQ(value, 8);   // 8 remonte jusqu'à la racine
    EXPECT_EQ(heap_size(heap), 3);
    ExpectHeapProperty(heap);

    heap_destroy(heap);
}

TEST(Heap, PopReturnsValuesInDescendingOrder)
{
    Heap* heap = heap_create();
    ASSERT_NE(heap, nullptr);

    int input[] = {4, 9, 1, 7, 3, 8, 2};
    for (int v : input) ASSERT_TRUE(heap_push(heap, v));
    ExpectHeapProperty(heap);

    int expected[] = {9, 8, 7, 4, 3, 2, 1};
    for (int e : expected)
    {
        int value = 0;
        ASSERT_TRUE(heap_pop(heap, &value));
        EXPECT_EQ(value, e);
        ExpectHeapProperty(heap);            // l'invariant tient après chaque pop
    }
    EXPECT_TRUE(heap_is_empty(heap));

    heap_destroy(heap);
}

TEST(Heap, DuplicatesAndNegativeValues)
{
    Heap* heap = heap_create();
    ASSERT_NE(heap, nullptr);

    int input[] = {-5, 2, 2, -1, 2, 0};
    for (int v : input) ASSERT_TRUE(heap_push(heap, v));

    int expected[] = {2, 2, 2, 0, -1, -5};
    for (int e : expected)
    {
        int value = 0;
        ASSERT_TRUE(heap_pop(heap, &value));
        EXPECT_EQ(value, e);
    }

    heap_destroy(heap);
}

TEST(Heap, GrowsBeyondInitialCapacity)
{
    Heap* heap = heap_create();
    ASSERT_NE(heap, nullptr);

    for (int i = 0; i < 100; i++) ASSERT_TRUE(heap_push(heap, i));

    EXPECT_EQ(heap_size(heap), 100);
    EXPECT_GE(heap->capacity, 100);          // 4 -> 8 -> 16 -> 32 -> 64 -> 128
    ExpectHeapProperty(heap);

    int value = 0;
    EXPECT_TRUE(heap_peek(heap, &value));
    EXPECT_EQ(value, 99);

    heap_destroy(heap);
}

TEST(Heap, GrowReallocFails)
{
    Heap* heap = heap_create();
    ASSERT_NE(heap, nullptr);

    for (int i = 1; i <= HEAP_INITIAL_CAPACITY; i++) ASSERT_TRUE(heap_push(heap, i));   // tableau plein
    int* old_data = heap->data;

    ds_malloc_fail_after(0);                 // le realloc du prochain push échoue
    EXPECT_FALSE(heap_push(heap, 100));
    ds_malloc_reset();

    EXPECT_EQ(heap->data, old_data);         // l'ancien tableau est conservé
    EXPECT_EQ(heap->capacity, HEAP_INITIAL_CAPACITY);
    EXPECT_EQ(heap_size(heap), HEAP_INITIAL_CAPACITY);
    ExpectHeapProperty(heap);

    int value = 0;
    EXPECT_TRUE(heap_peek(heap, &value));
    EXPECT_EQ(value, HEAP_INITIAL_CAPACITY); // 100 n'a pas été ajouté

    EXPECT_TRUE(heap_push(heap, 100));       // de nouveau utilisable : l'agrandissement réussit
    EXPECT_TRUE(heap_peek(heap, &value));
    EXPECT_EQ(value, 100);

    heap_destroy(heap);
}

TEST(Heap, PopWithNullOutStillRemoves)
{
    Heap* heap = heap_create();
    ASSERT_NE(heap, nullptr);

    EXPECT_TRUE(heap_push(heap, 1));
    EXPECT_TRUE(heap_push(heap, 2));
    EXPECT_TRUE(heap_pop(heap, NULL));

    int value = 0;
    EXPECT_TRUE(heap_peek(heap, &value));
    EXPECT_EQ(value, 1);

    heap_destroy(heap);
}

TEST(Heap, PopAndPeekOnEmptyHeap)
{
    Heap* heap = heap_create();
    ASSERT_NE(heap, nullptr);

    int value = -1;
    EXPECT_FALSE(heap_pop(heap, &value));
    EXPECT_FALSE(heap_peek(heap, &value));
    EXPECT_EQ(value, -1);                    // out non modifié en cas d'échec

    heap_destroy(heap);
}

TEST(Heap, OperationsOnNull)
{
    int value = 0;
    EXPECT_FALSE(heap_push(NULL, 1));
    EXPECT_FALSE(heap_pop(NULL, &value));
    EXPECT_FALSE(heap_peek(NULL, &value));
    EXPECT_EQ(heap_size(NULL), 0);
    EXPECT_TRUE(heap_is_empty(NULL));
    heap_clear(NULL);
}

TEST(Heap, ClearThenReuse)
{
    Heap* heap = heap_create();
    ASSERT_NE(heap, nullptr);

    for (int i = 0; i < 10; i++) ASSERT_TRUE(heap_push(heap, i));
    int capacity = heap->capacity;

    heap_clear(heap);
    EXPECT_TRUE(heap_is_empty(heap));
    EXPECT_EQ(heap->capacity, capacity);     // la mémoire est gardée pour être réutilisée

    EXPECT_TRUE(heap_push(heap, 3));
    EXPECT_TRUE(heap_push(heap, 7));
    int value = 0;
    EXPECT_TRUE(heap_pop(heap, &value));
    EXPECT_EQ(value, 7);

    heap_destroy(heap);
}

TEST(Heap, StressRandomOperations)
{
    Heap* heap = heap_create();
    ASSERT_NE(heap, nullptr);

    // Modèle de référence : un tableau non trié. Le maximum est cherché par un
    // simple parcours, et chaque pop du heap doit renvoyer exactement ce maximum.
    static int model[10000];
    int count = 0;

    srand(42);
    for (int i = 0; i < 10000; i++)
    {
        int op = rand() % 3;      // 0 push, 1 pop, 2 peek
        int value = rand() % 1000;

        if (op == 0)
        {
            ASSERT_TRUE(heap_push(heap, value));
            model[count++] = value;
        }
        else
        {
            int out = -1;
            bool ok = (op == 1) ? heap_pop(heap, &out) : heap_peek(heap, &out);
            ASSERT_EQ(ok, count > 0);
            if (!ok) continue;

            int max_index = 0;
            for (int k = 1; k < count; k++)
                if (model[k] > model[max_index]) max_index = k;
            ASSERT_EQ(out, model[max_index]);

            if (op == 1) model[max_index] = model[--count];   // retire le max du modèle
        }
    }

    EXPECT_EQ(heap_size(heap), count);
    ExpectHeapProperty(heap);

    heap_clear(heap);
    EXPECT_TRUE(heap_is_empty(heap));

    heap_destroy(heap);
}