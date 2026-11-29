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