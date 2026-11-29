#include <gtest/gtest.h>
#include "linked_list.h"
#include <cstdlib>
#include "ds_alloc.h"


TEST(LinkedList, CreateMallocFails)
{
    ds_malloc_fail_after(0);
    EXPECT_EQ(ll_create(), nullptr);
    ds_malloc_reset();
}

TEST(LinkedList, PushMallocFails)
{
    Linked_list* list = ll_create();
    ASSERT_NE(list, nullptr);
    EXPECT_TRUE(ll_push_front(list, 1));
    EXPECT_TRUE(ll_push_front(list, 2));
    Node* old_head = list->head;
    Node* old_tail = list->tail;
    
    ds_malloc_fail_after(0);
    EXPECT_FALSE(ll_push_front(list, 3));
    EXPECT_FALSE(ll_push_front(list, 4));
    ds_malloc_reset();

    EXPECT_EQ(list->size, 2);
    EXPECT_EQ(list->head, old_head);
    EXPECT_EQ(list->tail, old_tail);

    ll_destroy(list);
}

TEST(LinkedList, CreateReturnEmptyList)
{
    Linked_list* list = ll_create();

    ASSERT_NE(list, nullptr);
    EXPECT_EQ(list->head, nullptr);
    EXPECT_EQ(list->tail, nullptr);
    EXPECT_EQ(list->size, 0);


    ll_destroy(list);
}

TEST(LinkedList, DestroyNullDoesNothing)
{

    ll_destroy(NULL);
    SUCCEED();
}

TEST(LinkedList, PushFrontOnEmptyList)
{
    Linked_list* list = ll_create();

    ASSERT_NE(list, nullptr);

    EXPECT_TRUE(ll_push_front(list, 4));
    ASSERT_NE(list->head, nullptr);
    EXPECT_EQ(list->head, list->tail); // list was empty, so it should have one node, this node is the head ad the tail at same time
    EXPECT_EQ(list->head->value, 4);
    EXPECT_EQ(list->size, 1);

    ll_destroy(list);
}


TEST(LinkedList, PushFrontSeveralValues)
{
    Linked_list* list = ll_create();

    ASSERT_NE(list, nullptr);

    EXPECT_TRUE(ll_push_front(list, 1));
    EXPECT_TRUE(ll_push_front(list, 2));
    EXPECT_TRUE(ll_push_front(list, 3));

    ASSERT_NE(list->head, nullptr);
    ASSERT_NE(list->tail, nullptr);


    EXPECT_EQ(list->head->value, 3);
    EXPECT_EQ(list->tail->value, 1);
    EXPECT_EQ(list->size, 3);

    ll_destroy(list);
}

TEST(LinkedList, PushFrontNullList)
{
    Linked_list* list = ll_create();

    ASSERT_NE(list, nullptr);

    EXPECT_EQ(ll_push_front(NULL, 0), false);
    EXPECT_EQ(list->size, 0);

    ll_destroy(list);
}

TEST(LinkedList, SizeAndIsEmptyOnNewList)
{
    Linked_list* list = ll_create();

    ASSERT_NE(list, nullptr);

    EXPECT_EQ(ll_size(list), 0);
    EXPECT_TRUE(ll_is_empty(list));
    
    ll_destroy(list);
}

TEST(LinkedList, SizeAndIsEmptyAfterPush)
{
    Linked_list* list = ll_create();

    ASSERT_NE(list, nullptr);

    EXPECT_TRUE(ll_push_front(list, 5));

    EXPECT_EQ(ll_size(list), 1);
    EXPECT_FALSE(ll_is_empty(list));
    
    ll_destroy(list);
}


TEST(LinkedList, SizeAndIsEmptyOnNull)
{

    EXPECT_EQ(ll_size(NULL), 0);
    EXPECT_TRUE(ll_is_empty(NULL));
}


TEST(LinkedList, PushBackOnEmptyList)
{
    Linked_list* list = ll_create();

    ASSERT_NE(list, nullptr);

    EXPECT_TRUE(ll_push_back(list, 7));
    
    ASSERT_NE(list->tail, nullptr);

    EXPECT_EQ(list->head, list->tail); // list was empty, so it should have one node, this node is the head ad the tail at same time
    EXPECT_EQ(list->tail->value, 7);
    EXPECT_EQ(list->tail->next, nullptr);
    EXPECT_EQ(list->size, 1);

    ll_destroy(list);
}


TEST(LinkedList, PushBackSeveralValues)
{
    Linked_list* list = ll_create();

    ASSERT_NE(list, nullptr);

    EXPECT_TRUE(ll_push_back(list, 1));
    EXPECT_TRUE(ll_push_back(list, 2));
    EXPECT_TRUE(ll_push_back(list, 3));

    ASSERT_NE(list->head, nullptr);
    ASSERT_NE(list->tail, nullptr);


    EXPECT_EQ(list->head->value, 1);
    EXPECT_EQ(list->tail->value, 3);
    EXPECT_EQ(list->size, 3);
    EXPECT_EQ(list->tail->next, nullptr);

    ll_destroy(list);
}

TEST(LinkedList, PushBackNullList)
{
    Linked_list* list = ll_create();

    ASSERT_NE(list, nullptr);

    EXPECT_EQ(ll_push_back(NULL, 0), false);
    EXPECT_EQ(list->size, 0);

    ll_destroy(list);
}


TEST(LinkedList, PushBackAndFront)
{
    Linked_list* list = ll_create();

    ASSERT_NE(list, nullptr);

    EXPECT_TRUE(ll_push_back(list, 1));
    EXPECT_TRUE(ll_push_front(list, 2));
    EXPECT_TRUE(ll_push_back(list, 3));
    

    ASSERT_NE(list->head, nullptr);
    ASSERT_NE(list->tail, nullptr);


    EXPECT_EQ(list->head->value, 2);
    EXPECT_EQ(list->tail->value, 3);
    EXPECT_EQ(list->head->next->value, 1);
    EXPECT_EQ(list->size, 3);
    EXPECT_EQ(list->tail->next, nullptr);

    ll_destroy(list);
}



TEST(LinkedList, PopFrontOnEmptyList)
{
    Linked_list* list = ll_create();

    ASSERT_NE(list, nullptr);

    EXPECT_FALSE(ll_pop_front(list));
    
    ll_destroy(list);
}

TEST(LinkedList, PopFrontOnOneElementList)
{
    Linked_list* list = ll_create();

    ASSERT_NE(list, nullptr);

    EXPECT_TRUE(ll_push_back(list, 1));

    EXPECT_TRUE(ll_pop_front(list));

    EXPECT_EQ(list->head, nullptr);
    EXPECT_EQ(list->tail, nullptr);
    
    EXPECT_EQ(list->size, 0);

    ll_destroy(list);
}

TEST(LinkedList, PopFrontOnList)
{
    Linked_list* list = ll_create();

    ASSERT_NE(list, nullptr);

    EXPECT_TRUE(ll_push_back(list, 1));
    EXPECT_TRUE(ll_push_front(list, 2));
    EXPECT_TRUE(ll_push_back(list, 3));
    

    ASSERT_NE(list->head, nullptr);
    ASSERT_NE(list->tail, nullptr);

    EXPECT_TRUE(ll_pop_front(list));


    EXPECT_EQ(list->head->value, 1);
    EXPECT_EQ(list->tail->value, 3);
    EXPECT_EQ(list->size, 2);

    ll_destroy(list);
}

TEST(LinkedList, PopNullList)
{
    EXPECT_FALSE(ll_pop_front(NULL));

}

TEST(LinkedList, FindOnEmptyList)
{
    Linked_list* list = ll_create();

    ASSERT_NE(list, nullptr);

    EXPECT_FALSE(ll_find(list, 5));

    ll_destroy(list);
}

TEST(LinkedList, FindOnNull)
{
    EXPECT_FALSE(ll_find(NULL, 5));

}

TEST(LinkedList, FindOnList)
{
    Linked_list* list = ll_create();

    ASSERT_NE(list, nullptr);

    EXPECT_TRUE(ll_push_back(list, 1));
    EXPECT_TRUE(ll_push_front(list, 2));
    EXPECT_TRUE(ll_push_back(list, 3));
    

    ASSERT_NE(list->head, nullptr);
    ASSERT_NE(list->tail, nullptr);

    EXPECT_FALSE(ll_find(list, 5));
    EXPECT_TRUE(ll_find(list, 2));

    EXPECT_TRUE(ll_pop_front(list));

    EXPECT_FALSE(ll_find(list, 2));

    EXPECT_EQ(ll_size(list), 2);

    ll_destroy(list);
}

TEST(LinkedList, RemoveOnEmptyList)
{
    Linked_list* list = ll_create();

    ASSERT_NE(list, nullptr);

    EXPECT_FALSE(ll_remove(list, 5));

    ll_destroy(list);
}

TEST(LinkedList, RemoveOnNull)
{
    EXPECT_FALSE(ll_remove(NULL, 5));
}

TEST(LinkedList, RemoveAbsentValue)
{
    Linked_list* list = ll_create();

    ASSERT_NE(list, nullptr);

    EXPECT_TRUE(ll_push_back(list, 1));
    EXPECT_TRUE(ll_push_back(list, 2));
    EXPECT_TRUE(ll_push_back(list, 3));

    EXPECT_FALSE(ll_remove(list, 5));

    EXPECT_TRUE(ll_remove(list, 2));

    EXPECT_FALSE(ll_remove(list, 2));

    EXPECT_EQ(ll_size(list), 2);

    ll_destroy(list);
}

TEST(LinkedList, RemoveHeadMiddleTail)
{
    Linked_list* list = ll_create();

    ASSERT_NE(list, nullptr);

    EXPECT_TRUE(ll_push_back(list, 1));
    EXPECT_TRUE(ll_push_back(list, 2));
    EXPECT_TRUE(ll_push_back(list, 3));
    EXPECT_TRUE(ll_push_back(list, 4));
    
    EXPECT_TRUE(ll_remove(list, 2));
    EXPECT_FALSE(ll_find(list, 2));
    EXPECT_EQ(ll_size(list), 3);

    EXPECT_TRUE(ll_remove(list, 1));
    EXPECT_EQ(list->head->value, 3);

    EXPECT_TRUE(ll_remove(list, 4));
    EXPECT_EQ(list->tail->value, 3);
    EXPECT_EQ(list->tail->next, nullptr);

    ll_destroy(list);
}

TEST(LinkedList, ClearOnEmptyList)
{
    Linked_list* list = ll_create();

    ASSERT_NE(list, nullptr);

    ll_clear(list);

    EXPECT_EQ(ll_size(list), 0);
    EXPECT_EQ(list->head, nullptr);
    EXPECT_EQ(list->tail, nullptr);

    ll_destroy(list);
}

TEST(LinkedList, ClearOnNull)
{
    ll_clear(NULL);

    SUCCEED();
}

TEST(LinkedList, ClearThenReuse)
{
    Linked_list* list = ll_create();

    ASSERT_NE(list, nullptr);

    EXPECT_TRUE(ll_push_back(list, 1));
    EXPECT_TRUE(ll_push_back(list, 2));

    EXPECT_EQ(ll_size(list), 2);

    ll_clear(list);

    EXPECT_EQ(ll_size(list), 0);
    EXPECT_EQ(list->head, nullptr);
    EXPECT_EQ(list->tail, nullptr);

    EXPECT_TRUE(ll_push_back(list, 1));

    EXPECT_EQ(ll_size(list), 1);
    EXPECT_EQ(list->head, list->tail);
    EXPECT_EQ(list->head->value, 1);

    ll_destroy(list);
}



TEST(LinkedList, StressRandomOperations)

{

    Linked_list* list = ll_create();

    ASSERT_NE(list, nullptr);


    srand(42); // graine fixe : même suite d'opérations à chaque lancement

    int expected = 0; // notre propre comptage, en parallèle de la liste


    for (int i = 0; i < 10000; i++)

    {

        int op = rand() % 3; // 0 = push_back, 1 = pop_front, 2 = remove

        int value = rand() % 10; // petites valeurs : remove trouve souvent quelque chose


        if (op == 0)

        {

            ASSERT_TRUE(ll_push_back(list, value));
            expected++;

        }

        else if (op == 1)

        {

            if (ll_pop_front(list)) expected--;

        }

        else

        {

            if (ll_remove(list, value)) expected--;

        }

    }


    // 1. la taille stockée correspond à notre comptage

    EXPECT_EQ(ll_size(list), expected);


    // 2. le parcours réel compte autant de nœuds que size

    int count = 0;

    Node* last = nullptr;

    for (Node* current = list->head; current != nullptr; current = current->next)

    {

        last = current;

        count++;

    }

    EXPECT_EQ(count, ll_size(list));


    // 3. head et tail cohérents

    if (expected == 0)

    {

        EXPECT_EQ(list->head, nullptr);

        EXPECT_EQ(list->tail, nullptr);

    }

    else

    {

        EXPECT_EQ(list->tail, last); // tail est bien le dernier nœud du parcours

        EXPECT_EQ(list->tail->next, nullptr);

    }


    // 4. vidage total puis vérification

    ll_clear(list);

    EXPECT_TRUE(ll_is_empty(list));

    EXPECT_EQ(list->head, nullptr);

    EXPECT_EQ(list->tail, nullptr);


    ll_destroy(list);

}

TEST(LinkedList, PeekFront)
{
    Linked_list* list = ll_create();
    ASSERT_NE(list, nullptr);
    int value = -1;

    EXPECT_FALSE(ll_peek_front(list, &value));   // liste vide
    EXPECT_EQ(value, -1);                        // out non modifié

    EXPECT_TRUE(ll_push_back(list, 1));
    EXPECT_TRUE(ll_push_back(list, 2));
    EXPECT_TRUE(ll_peek_front(list, &value));
    EXPECT_EQ(value, 1);
    EXPECT_EQ(ll_size(list), 2);                 // rien n'a été retiré

    ll_destroy(list);
}

TEST(LinkedList, PeekFrontOnNull)
{
    int value = 0;
    EXPECT_FALSE(ll_peek_front(NULL, &value));

    Linked_list* list = ll_create();
    ASSERT_NE(list, nullptr);
    EXPECT_TRUE(ll_push_back(list, 1));
    EXPECT_FALSE(ll_peek_front(list, NULL));     // out NULL
    ll_destroy(list);
}