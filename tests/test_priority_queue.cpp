#include <gtest/gtest.h>
#include "priority_queue.h"
#include <cstdlib>
#include "ds_alloc.h"

// Invariant : chaque parent sort avant (ou en même temps que) ses enfants.
static void ExpectPqProperty(const PriorityQueue* pq)
{
    ASSERT_LE(pq->size, pq->capacity);
    for (int i = 1; i < pq->size; i++)
    {
        const PQItem& parent = pq->items[(i - 1) / 2];
        const PQItem& child = pq->items[i];
        bool ok = parent.priority > child.priority ||
                  (parent.priority == child.priority && parent.seq < child.seq);
        EXPECT_TRUE(ok) << "violation à l'indice " << i;
    }
}

TEST(PriorityQueue, CreateReturnEmptyQueue)
{
    PriorityQueue* pq = pq_create();
    ASSERT_NE(pq, nullptr);

    EXPECT_TRUE(pq_is_empty(pq));
    EXPECT_EQ(pq_size(pq), 0);
    EXPECT_EQ(pq->capacity, PQ_INITIAL_CAPACITY);

    pq_destroy(pq);
}

TEST(PriorityQueue, CreateMallocFails)
{
    ds_malloc_fail_after(0);
    EXPECT_EQ(pq_create(), nullptr);
    ds_malloc_reset();
}

TEST(PriorityQueue, CreateSecondMallocFails)
{
    ds_malloc_fail_after(1);                  // la structure réussit, le tableau échoue
    EXPECT_EQ(pq_create(), nullptr);          // Valgrind : 0 fuite
    ds_malloc_reset();
}

TEST(PriorityQueue, DestroyNullDoesNothing)
{
    pq_destroy(NULL);
    SUCCEED();
}

TEST(PriorityQueue, PopByPriorityOrder)
{
    PriorityQueue* pq = pq_create();
    ASSERT_NE(pq, nullptr);

    // (valeur, priorité)
    EXPECT_TRUE(pq_push(pq, 100, 2));
    EXPECT_TRUE(pq_push(pq, 200, 5));
    EXPECT_TRUE(pq_push(pq, 300, 1));
    EXPECT_TRUE(pq_push(pq, 400, 4));
    ExpectPqProperty(pq);

    int expected_values[] = {200, 400, 100, 300};
    int expected_priorities[] = {5, 4, 2, 1};
    for (int k = 0; k < 4; k++)
    {
        int value = 0, priority = 0;
        ASSERT_TRUE(pq_pop(pq, &value, &priority));
        EXPECT_EQ(value, expected_values[k]);
        EXPECT_EQ(priority, expected_priorities[k]);
        ExpectPqProperty(pq);
    }
    EXPECT_TRUE(pq_is_empty(pq));

    pq_destroy(pq);
}

TEST(PriorityQueue, EqualPrioritiesAreFifo)
{
    PriorityQueue* pq = pq_create();
    ASSERT_NE(pq, nullptr);

    for (int v = 1; v <= 10; v++) ASSERT_TRUE(pq_push(pq, v, 3));   // tous de même priorité
    ASSERT_TRUE(pq_push(pq, 99, 7));                                 // un urgent arrive après

    int value = 0;
    ASSERT_TRUE(pq_pop(pq, &value, NULL));
    EXPECT_EQ(value, 99);                                            // l'urgent passe devant
    for (int v = 1; v <= 10; v++)
    {
        ASSERT_TRUE(pq_pop(pq, &value, NULL));
        EXPECT_EQ(value, v);                                         // puis ordre d'arrivée
    }

    pq_destroy(pq);
}

TEST(PriorityQueue, PeekDoesNotRemove)
{
    PriorityQueue* pq = pq_create();
    ASSERT_NE(pq, nullptr);

    EXPECT_TRUE(pq_push(pq, 10, 1));
    EXPECT_TRUE(pq_push(pq, 20, 9));

    int value = 0, priority = 0;
    EXPECT_TRUE(pq_peek(pq, &value, &priority));
    EXPECT_EQ(value, 20);
    EXPECT_EQ(priority, 9);
    EXPECT_EQ(pq_size(pq), 2);

    pq_destroy(pq);
}

TEST(PriorityQueue, GrowsBeyondInitialCapacity)
{
    PriorityQueue* pq = pq_create();
    ASSERT_NE(pq, nullptr);

    for (int i = 0; i < 100; i++) ASSERT_TRUE(pq_push(pq, i, i % 10));
    EXPECT_EQ(pq_size(pq), 100);
    EXPECT_GE(pq->capacity, 100);
    ExpectPqProperty(pq);

    int value = 0, priority = 0;
    EXPECT_TRUE(pq_peek(pq, &value, &priority));
    EXPECT_EQ(priority, 9);
    EXPECT_EQ(value, 9);                      // premier arrivé parmi ceux de priorité 9

    pq_destroy(pq);
}

TEST(PriorityQueue, GrowReallocFails)
{
    PriorityQueue* pq = pq_create();
    ASSERT_NE(pq, nullptr);

    for (int i = 1; i <= PQ_INITIAL_CAPACITY; i++) ASSERT_TRUE(pq_push(pq, i, i));
    PQItem* old_items = pq->items;

    ds_malloc_fail_after(0);
    EXPECT_FALSE(pq_push(pq, 100, 100));
    ds_malloc_reset();

    EXPECT_EQ(pq->items, old_items);          // l'ancien tableau est conservé
    EXPECT_EQ(pq_size(pq), PQ_INITIAL_CAPACITY);
    ExpectPqProperty(pq);

    EXPECT_TRUE(pq_push(pq, 100, 100));       // de nouveau utilisable
    int value = 0;
    EXPECT_TRUE(pq_peek(pq, &value, NULL));
    EXPECT_EQ(value, 100);

    pq_destroy(pq);
}

TEST(PriorityQueue, PopAndPeekOnEmptyQueue)
{
    PriorityQueue* pq = pq_create();
    ASSERT_NE(pq, nullptr);

    int value = -1, priority = -1;
    EXPECT_FALSE(pq_pop(pq, &value, &priority));
    EXPECT_FALSE(pq_peek(pq, &value, &priority));
    EXPECT_EQ(value, -1);
    EXPECT_EQ(priority, -1);

    pq_destroy(pq);
}

TEST(PriorityQueue, OperationsOnNull)
{
    int value = 0, priority = 0;
    EXPECT_FALSE(pq_push(NULL, 1, 1));
    EXPECT_FALSE(pq_pop(NULL, &value, &priority));
    EXPECT_FALSE(pq_peek(NULL, &value, &priority));
    EXPECT_EQ(pq_size(NULL), 0);
    EXPECT_TRUE(pq_is_empty(NULL));
    pq_clear(NULL);
}

TEST(PriorityQueue, ClearThenReuse)
{
    PriorityQueue* pq = pq_create();
    ASSERT_NE(pq, nullptr);

    for (int i = 0; i < 10; i++) ASSERT_TRUE(pq_push(pq, i, i));
    pq_clear(pq);
    EXPECT_TRUE(pq_is_empty(pq));

    EXPECT_TRUE(pq_push(pq, 5, 1));
    EXPECT_TRUE(pq_push(pq, 6, 2));
    int value = 0;
    EXPECT_TRUE(pq_pop(pq, &value, NULL));
    EXPECT_EQ(value, 6);

    pq_destroy(pq);
}

TEST(PriorityQueue, StressRandomOperations)
{
    PriorityQueue* pq = pq_create();
    ASSERT_NE(pq, nullptr);

    // Modèle de référence : tableau non trié de (valeur, priorité, ordre d'arrivée).
    // Chaque pop doit renvoyer l'élément de plus haute priorité, le plus ancien en cas d'égalité.
    struct Ref { int value; int priority; int seq; };
    static Ref model[10000];
    int count = 0, seq = 0;

    srand(42);
    for (int i = 0; i < 10000; i++)
    {
        int op = rand() % 3;      // 0 push, 1 pop, 2 peek
        int value = rand() % 1000;
        int priority = rand() % 5; // peu de priorités différentes : beaucoup d'égalités à départager

        if (op == 0)
        {
            ASSERT_TRUE(pq_push(pq, value, priority));
            model[count++] = {value, priority, seq++};
        }
        else
        {
            int out_value = -1, out_priority = -1;
            bool ok = (op == 1) ? pq_pop(pq, &out_value, &out_priority)
                                : pq_peek(pq, &out_value, &out_priority);
            ASSERT_EQ(ok, count > 0);
            if (!ok) continue;

            int best = 0;
            for (int k = 1; k < count; k++)
                if (model[k].priority > model[best].priority ||
                    (model[k].priority == model[best].priority && model[k].seq < model[best].seq))
                    best = k;
            ASSERT_EQ(out_value, model[best].value);
            ASSERT_EQ(out_priority, model[best].priority);

            if (op == 1) model[best] = model[--count];
        }
    }

    EXPECT_EQ(pq_size(pq), count);
    ExpectPqProperty(pq);

    pq_clear(pq);
    EXPECT_TRUE(pq_is_empty(pq));

    pq_destroy(pq);
}
