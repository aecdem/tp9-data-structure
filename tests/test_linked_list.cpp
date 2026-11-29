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