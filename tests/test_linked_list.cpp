#include <gtest/gtest.h>
#include "linked_list.h"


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