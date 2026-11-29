#include <gtest/gtest.h>
#include "doubly_linked_list.h"
#include <cstdlib>
#include "ds_alloc.h"


static void ExpectLinksConsistent(const DList* list)
{
    if (list->size == 0)
    {
        EXPECT_EQ(list->head, nullptr);
        EXPECT_EQ(list->tail, nullptr);
        return;
    }

    ASSERT_NE(list->head, nullptr);
    ASSERT_NE(list->tail, nullptr);
    EXPECT_EQ(list->head->prev, nullptr);
    EXPECT_EQ(list->tail->next, nullptr);

    int forward = 0;
    DNode* last = nullptr;
    for (DNode* current = list->head; current != nullptr; current = current->next)
    {
        if (current->next != nullptr)
        {
            EXPECT_EQ(current->next->prev, current);
        }
            
        last = current;
        forward++;
    }
    EXPECT_EQ(forward, list->size);
    EXPECT_EQ(last, list->tail);

    int backward = 0;
    DNode* first = nullptr;
    for (DNode* current = list->tail; current != nullptr; current = current->prev)
    {
        first = current;
        backward++;
    }
    EXPECT_EQ(backward, list->size);
    EXPECT_EQ(first, list->head);
}


TEST(DoublyLinkedList, CreateMallocFails)
{
    ds_malloc_fail_after(0);
    EXPECT_EQ(dll_create(), nullptr);
    ds_malloc_reset();
}

TEST(DoublyLinkedList, PushMallocFails)
{
    DList* list = dll_create();
    ASSERT_NE(list, nullptr);
    EXPECT_TRUE(dll_push_front(list, 1));
    EXPECT_TRUE(dll_push_front(list, 2));
    DNode* old_head = list->head;
    DNode* old_tail = list->tail;

    ds_malloc_fail_after(0);
    EXPECT_FALSE(dll_push_front(list, 3));
    EXPECT_FALSE(dll_push_back(list, 4));
    ds_malloc_reset();

    EXPECT_EQ(list->size, 2);
    EXPECT_EQ(list->head, old_head);
    EXPECT_EQ(list->tail, old_tail);
    ExpectLinksConsistent(list);

    EXPECT_TRUE(dll_push_back(list, 4)); // de nouveau utilisable
    ExpectLinksConsistent(list);

    dll_destroy(list);
}

TEST(DoublyLinkedList, CreateReturnEmptyList)
{
    DList* list = dll_create();

    ASSERT_NE(list, nullptr);
    EXPECT_EQ(list->head, nullptr);
    EXPECT_EQ(list->tail, nullptr);
    EXPECT_EQ(list->size, 0);

    dll_destroy(list);
}

TEST(DoublyLinkedList, DestroyNullDoesNothing)
{
    dll_destroy(NULL);
    SUCCEED();
}

TEST(DoublyLinkedList, PushFrontOnEmptyList)
{
    DList* list = dll_create();

    ASSERT_NE(list, nullptr);

    EXPECT_TRUE(dll_push_front(list, 4));
    ASSERT_NE(list->head, nullptr);
    EXPECT_EQ(list->head, list->tail); // un seul nœud : à la fois head et tail
    EXPECT_EQ(list->head->value, 4);
    EXPECT_EQ(list->head->prev, nullptr);
    EXPECT_EQ(list->head->next, nullptr);
    EXPECT_EQ(list->size, 1);

    dll_destroy(list);
}

TEST(DoublyLinkedList, PushFrontSeveralValues)
{
    DList* list = dll_create();

    ASSERT_NE(list, nullptr);

    EXPECT_TRUE(dll_push_front(list, 1));
    EXPECT_TRUE(dll_push_front(list, 2));
    EXPECT_TRUE(dll_push_front(list, 3));

    ASSERT_NE(list->head, nullptr);
    ASSERT_NE(list->tail, nullptr);

    EXPECT_EQ(list->head->value, 3);
    EXPECT_EQ(list->tail->value, 1);
    EXPECT_EQ(list->size, 3);
    EXPECT_EQ(list->tail->prev->value, 2); // lien arrière depuis la queue
    ExpectLinksConsistent(list);

    dll_destroy(list);
}

TEST(DoublyLinkedList, PushFrontNullList)
{
    DList* list = dll_create();

    ASSERT_NE(list, nullptr);

    EXPECT_EQ(dll_push_front(NULL, 0), false);
    EXPECT_EQ(list->size, 0);

    dll_destroy(list);
}

TEST(DoublyLinkedList, SizeAndIsEmptyOnNewList)
{
    DList* list = dll_create();

    ASSERT_NE(list, nullptr);

    EXPECT_EQ(dll_size(list), 0);
    EXPECT_TRUE(dll_is_empty(list));

    dll_destroy(list);
}

TEST(DoublyLinkedList, SizeAndIsEmptyAfterPush)
{
    DList* list = dll_create();

    ASSERT_NE(list, nullptr);

    EXPECT_TRUE(dll_push_front(list, 5));

    EXPECT_EQ(dll_size(list), 1);
    EXPECT_FALSE(dll_is_empty(list));

    dll_destroy(list);
}

TEST(DoublyLinkedList, SizeAndIsEmptyOnNull)
{
    EXPECT_EQ(dll_size(NULL), 0);
    EXPECT_TRUE(dll_is_empty(NULL));
}

TEST(DoublyLinkedList, PushBackOnEmptyList)
{
    DList* list = dll_create();

    ASSERT_NE(list, nullptr);

    EXPECT_TRUE(dll_push_back(list, 7));

    ASSERT_NE(list->tail, nullptr);

    EXPECT_EQ(list->head, list->tail); // un seul nœud : à la fois head et tail
    EXPECT_EQ(list->tail->value, 7);
    EXPECT_EQ(list->tail->next, nullptr);
    EXPECT_EQ(list->tail->prev, nullptr);
    EXPECT_EQ(list->size, 1);

    dll_destroy(list);
}

TEST(DoublyLinkedList, PushBackSeveralValues)
{
    DList* list = dll_create();

    ASSERT_NE(list, nullptr);

    EXPECT_TRUE(dll_push_back(list, 1));
    EXPECT_TRUE(dll_push_back(list, 2));
    EXPECT_TRUE(dll_push_back(list, 3));

    ASSERT_NE(list->head, nullptr);
    ASSERT_NE(list->tail, nullptr);

    EXPECT_EQ(list->head->value, 1);
    EXPECT_EQ(list->tail->value, 3);
    EXPECT_EQ(list->size, 3);
    EXPECT_EQ(list->tail->next, nullptr);
    EXPECT_EQ(list->tail->prev->value, 2);
    ExpectLinksConsistent(list);

    dll_destroy(list);
}

TEST(DoublyLinkedList, PushBackNullList)
{
    DList* list = dll_create();

    ASSERT_NE(list, nullptr);

    EXPECT_EQ(dll_push_back(NULL, 0), false);
    EXPECT_EQ(list->size, 0);

    dll_destroy(list);
}

TEST(DoublyLinkedList, PushBackAndFront)
{
    DList* list = dll_create();

    ASSERT_NE(list, nullptr);

    EXPECT_TRUE(dll_push_back(list, 1));
    EXPECT_TRUE(dll_push_front(list, 2));
    EXPECT_TRUE(dll_push_back(list, 3));

    ASSERT_NE(list->head, nullptr);
    ASSERT_NE(list->tail, nullptr);

    EXPECT_EQ(list->head->value, 2);
    EXPECT_EQ(list->tail->value, 3);
    EXPECT_EQ(list->head->next->value, 1);
    EXPECT_EQ(list->tail->prev->value, 1);  // le nœud du milieu, vu depuis la queue
    EXPECT_EQ(list->size, 3);
    ExpectLinksConsistent(list);

    dll_destroy(list);
}

TEST(DoublyLinkedList, PopFrontOnEmptyList)
{
    DList* list = dll_create();

    ASSERT_NE(list, nullptr);

    EXPECT_FALSE(dll_pop_front(list));

    dll_destroy(list);
}

TEST(DoublyLinkedList, PopFrontOnOneElementList)
{
    DList* list = dll_create();

    ASSERT_NE(list, nullptr);

    EXPECT_TRUE(dll_push_back(list, 1));

    EXPECT_TRUE(dll_pop_front(list));

    EXPECT_EQ(list->head, nullptr);
    EXPECT_EQ(list->tail, nullptr);
    EXPECT_EQ(list->size, 0);

    dll_destroy(list);
}

TEST(DoublyLinkedList, PopFrontOnList)
{
    DList* list = dll_create();

    ASSERT_NE(list, nullptr);

    EXPECT_TRUE(dll_push_back(list, 1));
    EXPECT_TRUE(dll_push_front(list, 2));
    EXPECT_TRUE(dll_push_back(list, 3));

    ASSERT_NE(list->head, nullptr);
    ASSERT_NE(list->tail, nullptr);

    EXPECT_TRUE(dll_pop_front(list));

    EXPECT_EQ(list->head->value, 1);
    EXPECT_EQ(list->head->prev, nullptr);   // la nouvelle tête ne pointe plus sur le nœud libéré
    EXPECT_EQ(list->tail->value, 3);
    EXPECT_EQ(list->size, 2);
    ExpectLinksConsistent(list);

    dll_destroy(list);
}

TEST(DoublyLinkedList, PopNullList)
{
    EXPECT_FALSE(dll_pop_front(NULL));
}

// ---------- pop_back : nouveau par rapport à la linked list ----------

TEST(DoublyLinkedList, PopBackOnEmptyList)
{
    DList* list = dll_create();

    ASSERT_NE(list, nullptr);

    EXPECT_FALSE(dll_pop_back(list));

    dll_destroy(list);
}

TEST(DoublyLinkedList, PopBackOnOneElementList)
{
    DList* list = dll_create();

    ASSERT_NE(list, nullptr);

    EXPECT_TRUE(dll_push_back(list, 1));

    EXPECT_TRUE(dll_pop_back(list));

    EXPECT_EQ(list->head, nullptr);
    EXPECT_EQ(list->tail, nullptr);
    EXPECT_EQ(list->size, 0);

    dll_destroy(list);
}

TEST(DoublyLinkedList, PopBackOnList)
{
    DList* list = dll_create();

    ASSERT_NE(list, nullptr);

    EXPECT_TRUE(dll_push_back(list, 1));
    EXPECT_TRUE(dll_push_back(list, 2));
    EXPECT_TRUE(dll_push_back(list, 3));

    EXPECT_TRUE(dll_pop_back(list));

    EXPECT_EQ(list->tail->value, 2);
    EXPECT_EQ(list->tail->next, nullptr);   // la nouvelle queue ne pointe plus sur le nœud libéré
    EXPECT_EQ(list->head->value, 1);
    EXPECT_EQ(list->size, 2);
    ExpectLinksConsistent(list);

    EXPECT_TRUE(dll_push_back(list, 9));     // tail toujours utilisable après pop_back
    EXPECT_EQ(list->tail->value, 9);
    EXPECT_EQ(list->tail->prev->value, 2);
    ExpectLinksConsistent(list);

    dll_destroy(list);
}

TEST(DoublyLinkedList, PopBackNullList)
{
    EXPECT_FALSE(dll_pop_back(NULL));
}

// ---------------------------------------------------------------------

TEST(DoublyLinkedList, FindOnEmptyList)
{
    DList* list = dll_create();

    ASSERT_NE(list, nullptr);

    EXPECT_FALSE(dll_find(list, 5));

    dll_destroy(list);
}

TEST(DoublyLinkedList, FindOnNull)
{
    EXPECT_FALSE(dll_find(NULL, 5));
}

TEST(DoublyLinkedList, FindOnList)
{
    DList* list = dll_create();

    ASSERT_NE(list, nullptr);

    EXPECT_TRUE(dll_push_back(list, 1));
    EXPECT_TRUE(dll_push_front(list, 2));
    EXPECT_TRUE(dll_push_back(list, 3));

    ASSERT_NE(list->head, nullptr);
    ASSERT_NE(list->tail, nullptr);

    EXPECT_FALSE(dll_find(list, 5));
    EXPECT_TRUE(dll_find(list, 2));   // début
    EXPECT_TRUE(dll_find(list, 1));   // milieu
    EXPECT_TRUE(dll_find(list, 3));   // fin

    EXPECT_TRUE(dll_pop_front(list));

    EXPECT_FALSE(dll_find(list, 2));

    EXPECT_EQ(dll_size(list), 2);

    dll_destroy(list);
}

TEST(DoublyLinkedList, RemoveOnEmptyList)
{
    DList* list = dll_create();

    ASSERT_NE(list, nullptr);

    EXPECT_FALSE(dll_remove(list, 5));

    dll_destroy(list);
}

TEST(DoublyLinkedList, RemoveOnNull)
{
    EXPECT_FALSE(dll_remove(NULL, 5));
}

TEST(DoublyLinkedList, RemoveAbsentValue)
{
    DList* list = dll_create();

    ASSERT_NE(list, nullptr);

    EXPECT_TRUE(dll_push_back(list, 1));
    EXPECT_TRUE(dll_push_back(list, 2));
    EXPECT_TRUE(dll_push_back(list, 3));

    EXPECT_FALSE(dll_remove(list, 5));

    EXPECT_TRUE(dll_remove(list, 2));

    EXPECT_FALSE(dll_remove(list, 2));

    EXPECT_EQ(dll_size(list), 2);
    ExpectLinksConsistent(list);

    dll_destroy(list);
}

TEST(DoublyLinkedList, RemoveHeadMiddleTail)
{
    DList* list = dll_create();

    ASSERT_NE(list, nullptr);

    EXPECT_TRUE(dll_push_back(list, 1));
    EXPECT_TRUE(dll_push_back(list, 2));
    EXPECT_TRUE(dll_push_back(list, 3));
    EXPECT_TRUE(dll_push_back(list, 4));

    EXPECT_TRUE(dll_remove(list, 2));          // milieu
    EXPECT_FALSE(dll_find(list, 2));
    EXPECT_EQ(dll_size(list), 3);
    EXPECT_EQ(list->head->next->value, 3);     // 1 -> 3
    EXPECT_EQ(list->head->next->prev, list->head); // 3 <- 1
    ExpectLinksConsistent(list);

    EXPECT_TRUE(dll_remove(list, 1));          // tête
    EXPECT_EQ(list->head->value, 3);
    EXPECT_EQ(list->head->prev, nullptr);
    ExpectLinksConsistent(list);

    EXPECT_TRUE(dll_remove(list, 4));          // queue
    EXPECT_EQ(list->tail->value, 3);
    EXPECT_EQ(list->tail->next, nullptr);
    ExpectLinksConsistent(list);

    EXPECT_TRUE(dll_remove(list, 3));          // dernier élément
    EXPECT_EQ(list->head, nullptr);
    EXPECT_EQ(list->tail, nullptr);
    EXPECT_EQ(dll_size(list), 0);

    dll_destroy(list);
}

TEST(DoublyLinkedList, ClearOnEmptyList)
{
    DList* list = dll_create();

    ASSERT_NE(list, nullptr);

    dll_clear(list);

    EXPECT_EQ(dll_size(list), 0);
    EXPECT_EQ(list->head, nullptr);
    EXPECT_EQ(list->tail, nullptr);

    dll_destroy(list);
}

TEST(DoublyLinkedList, ClearOnNull)
{
    dll_clear(NULL);

    SUCCEED();
}

TEST(DoublyLinkedList, ClearThenReuse)
{
    DList* list = dll_create();

    ASSERT_NE(list, nullptr);

    EXPECT_TRUE(dll_push_back(list, 1));
    EXPECT_TRUE(dll_push_back(list, 2));

    EXPECT_EQ(dll_size(list), 2);

    dll_clear(list);

    EXPECT_EQ(dll_size(list), 0);
    EXPECT_EQ(list->head, nullptr);
    EXPECT_EQ(list->tail, nullptr);

    EXPECT_TRUE(dll_push_back(list, 1));

    EXPECT_EQ(dll_size(list), 1);
    EXPECT_EQ(list->head, list->tail);
    EXPECT_EQ(list->head->value, 1);
    EXPECT_EQ(list->head->prev, nullptr);
    EXPECT_EQ(list->head->next, nullptr);

    dll_destroy(list);
}

TEST(DoublyLinkedList, StressRandomOperations)
{
    DList* list = dll_create();

    ASSERT_NE(list, nullptr);

    srand(42);         // graine fixe : même suite d'opérations à chaque lancement
    int expected = 0;  // notre propre comptage, en parallèle de la liste

    for (int i = 0; i < 10000; i++)
    {
        int op = rand() % 5;     // 0 push_back, 1 push_front, 2 pop_front, 3 pop_back, 4 remove
        int value = rand() % 10; // petites valeurs : remove trouve souvent quelque chose

        if (op == 0)
        {
            ASSERT_TRUE(dll_push_back(list, value));
            expected++;
        }
        else if (op == 1)
        {
            ASSERT_TRUE(dll_push_front(list, value));
            expected++;
        }
        else if (op == 2)
        {
            if (dll_pop_front(list)) expected--;
        }
        else if (op == 3)
        {
            if (dll_pop_back(list)) expected--;
        }
        else
        {
            if (dll_remove(list, value)) expected--;
        }
    }

    // 1. la taille stockée correspond à notre comptage
    EXPECT_EQ(dll_size(list), expected);

    // 2. liens cohérents dans les deux sens (parcours avant et arrière = size)
    ExpectLinksConsistent(list);

    // 3. vidage total puis vérification
    dll_clear(list);
    EXPECT_TRUE(dll_is_empty(list));
    EXPECT_EQ(list->head, nullptr);
    EXPECT_EQ(list->tail, nullptr);

    dll_destroy(list);
}