#include <gtest/gtest.h>
#include "binary_tree.h"
#include <cstdlib>
#include "ds_alloc.h"

static int CheckBst(const BTNode* node, long low, long high)
{
    if (node == nullptr) return 0;
    EXPECT_GT(node->value, low);
    EXPECT_LT(node->value, high);
    return 1 + CheckBst(node->left, low, node->value) + CheckBst(node->right, node->value, high);
}

static void ExpectValidBst(const BinaryTree* tree)
{
    int nodes = CheckBst(tree->root, -2147483649L, 2147483648L);
    EXPECT_EQ(nodes, tree->size);
}


static BinaryTree* MakeSampleTree()
{
    BinaryTree* tree = bt_create();
    int values[] = {4, 2, 6, 1, 3, 5, 7};
    for (int v : values) bt_insert(tree, v);
    return tree;
}

TEST(BinaryTree, CreateReturnEmptyTree)
{
    BinaryTree* tree = bt_create();
    ASSERT_NE(tree, nullptr);

    EXPECT_EQ(tree->root, nullptr);
    EXPECT_TRUE(bt_is_empty(tree));
    EXPECT_EQ(bt_size(tree), 0);
    EXPECT_EQ(bt_height(tree), 0);

    bt_destroy(tree);
}

TEST(BinaryTree, CreateMallocFails)
{
    ds_malloc_fail_after(0);
    EXPECT_EQ(bt_create(), nullptr);
    ds_malloc_reset();
}

TEST(BinaryTree, DestroyNullDoesNothing)
{
    bt_destroy(NULL);
    SUCCEED();
}

TEST(BinaryTree, InsertAndContains)
{
    BinaryTree* tree = MakeSampleTree();
    ASSERT_NE(tree, nullptr);

    EXPECT_EQ(bt_size(tree), 7);
    for (int v = 1; v <= 7; v++) EXPECT_TRUE(bt_contains(tree, v));
    EXPECT_FALSE(bt_contains(tree, 0));
    EXPECT_FALSE(bt_contains(tree, 8));

    ASSERT_NE(tree->root, nullptr);
    EXPECT_EQ(tree->root->value, 4);
    EXPECT_EQ(tree->root->left->value, 2);
    EXPECT_EQ(tree->root->right->value, 6);
    ExpectValidBst(tree);

    bt_destroy(tree);
}

TEST(BinaryTree, DuplicateIsRejected)
{
    BinaryTree* tree = MakeSampleTree();
    ASSERT_NE(tree, nullptr);

    EXPECT_FALSE(bt_insert(tree, 3));
    EXPECT_EQ(bt_size(tree), 7);
    ExpectValidBst(tree);

    bt_destroy(tree);
}

TEST(BinaryTree, Traversals)
{
    BinaryTree* tree = MakeSampleTree();
    ASSERT_NE(tree, nullptr);
    int out[7];

    ASSERT_EQ(bt_inorder(tree, out, 7), 7);
    int in[] = {1, 2, 3, 4, 5, 6, 7};
    for (int k = 0; k < 7; k++) EXPECT_EQ(out[k], in[k]);

    ASSERT_EQ(bt_preorder(tree, out, 7), 7);
    int pre[] = {4, 2, 1, 3, 6, 5, 7};
    for (int k = 0; k < 7; k++) EXPECT_EQ(out[k], pre[k]);

    ASSERT_EQ(bt_postorder(tree, out, 7), 7);
    int post[] = {1, 3, 2, 5, 7, 6, 4};
    for (int k = 0; k < 7; k++) EXPECT_EQ(out[k], post[k]);

    bt_destroy(tree);
}

TEST(BinaryTree, TraversalRespectsCapacity)
{
    BinaryTree* tree = MakeSampleTree();
    ASSERT_NE(tree, nullptr);

    int out[3] = {0, 0, 0};
    EXPECT_EQ(bt_inorder(tree, out, 3), 3);
    EXPECT_EQ(out[0], 1);
    EXPECT_EQ(out[2], 3);
    EXPECT_EQ(bt_inorder(tree, out, 0), 0);
    EXPECT_EQ(bt_inorder(tree, NULL, 3), 0);

    bt_destroy(tree);
}

TEST(BinaryTree, MinMax)
{
    BinaryTree* tree = MakeSampleTree();
    ASSERT_NE(tree, nullptr);

    int value = 0;
    EXPECT_TRUE(bt_min(tree, &value)); EXPECT_EQ(value, 1);
    EXPECT_TRUE(bt_max(tree, &value)); EXPECT_EQ(value, 7);

    bt_destroy(tree);
}

TEST(BinaryTree, HeightBalancedVsDegenerate)
{
    BinaryTree* balanced = MakeSampleTree();
    ASSERT_NE(balanced, nullptr);
    EXPECT_EQ(bt_height(balanced), 3);

    BinaryTree* degenerate = bt_create();
    ASSERT_NE(degenerate, nullptr);
    for (int v = 1; v <= 7; v++) ASSERT_TRUE(bt_insert(degenerate, v));   // insertion triée
    EXPECT_EQ(bt_height(degenerate), 7);
    ExpectValidBst(degenerate);

    bt_destroy(balanced);
    bt_destroy(degenerate);
}

TEST(BinaryTree, RemoveLeaf)
{
    BinaryTree* tree = MakeSampleTree();
    ASSERT_NE(tree, nullptr);

    EXPECT_TRUE(bt_remove(tree, 1));
    EXPECT_FALSE(bt_contains(tree, 1));
    EXPECT_EQ(tree->root->left->left, nullptr);
    EXPECT_EQ(bt_size(tree), 6);
    ExpectValidBst(tree);

    bt_destroy(tree);
}

TEST(BinaryTree, RemoveNodeWithOneChild)
{
    BinaryTree* tree = MakeSampleTree();
    ASSERT_NE(tree, nullptr);

    EXPECT_TRUE(bt_remove(tree, 1));
    EXPECT_TRUE(bt_remove(tree, 2));
    EXPECT_EQ(tree->root->left->value, 3);
    EXPECT_EQ(bt_size(tree), 5);
    ExpectValidBst(tree);

    bt_destroy(tree);
}

TEST(BinaryTree, RemoveNodeWithTwoChildren)
{
    BinaryTree* tree = MakeSampleTree();
    ASSERT_NE(tree, nullptr);

    EXPECT_TRUE(bt_remove(tree, 6));
    EXPECT_EQ(tree->root->right->value, 7);
    EXPECT_EQ(tree->root->right->left->value, 5);
    EXPECT_FALSE(bt_contains(tree, 6));
    ExpectValidBst(tree);

    bt_destroy(tree);
}

TEST(BinaryTree, RemoveRoot)
{
    BinaryTree* tree = MakeSampleTree();
    ASSERT_NE(tree, nullptr);

    EXPECT_TRUE(bt_remove(tree, 4));
    EXPECT_EQ(tree->root->value, 5);
    EXPECT_EQ(bt_size(tree), 6);
    ExpectValidBst(tree);

    int out[6];
    ASSERT_EQ(bt_inorder(tree, out, 6), 6);
    int expected[] = {1, 2, 3, 5, 6, 7};
    for (int k = 0; k < 6; k++) EXPECT_EQ(out[k], expected[k]);

    bt_destroy(tree);
}

TEST(BinaryTree, RemoveAbsentValue)
{
    BinaryTree* tree = MakeSampleTree();
    ASSERT_NE(tree, nullptr);

    EXPECT_FALSE(bt_remove(tree, 42));
    EXPECT_EQ(bt_size(tree), 7);
    EXPECT_TRUE(bt_remove(tree, 3));
    EXPECT_FALSE(bt_remove(tree, 3));

    bt_destroy(tree);
}

TEST(BinaryTree, RemoveUntilEmpty)
{
    BinaryTree* tree = MakeSampleTree();
    ASSERT_NE(tree, nullptr);

    for (int v = 1; v <= 7; v++) EXPECT_TRUE(bt_remove(tree, v));
    EXPECT_EQ(tree->root, nullptr);
    EXPECT_TRUE(bt_is_empty(tree));

    bt_destroy(tree);
}

TEST(BinaryTree, InsertMallocFails)
{
    BinaryTree* tree = MakeSampleTree();
    ASSERT_NE(tree, nullptr);

    ds_malloc_fail_after(0);
    EXPECT_FALSE(bt_insert(tree, 8));
    ds_malloc_reset();

    EXPECT_EQ(bt_size(tree), 7);
    EXPECT_FALSE(bt_contains(tree, 8));
    EXPECT_EQ(tree->root->right->right->right, nullptr); 
    ExpectValidBst(tree);

    EXPECT_TRUE(bt_insert(tree, 8));
    bt_destroy(tree);
}

TEST(BinaryTree, OperationsOnEmptyTree)
{
    BinaryTree* tree = bt_create();
    ASSERT_NE(tree, nullptr);

    int value = -1, out[1];
    EXPECT_FALSE(bt_contains(tree, 1));
    EXPECT_FALSE(bt_remove(tree, 1));
    EXPECT_FALSE(bt_min(tree, &value));
    EXPECT_FALSE(bt_max(tree, &value));
    EXPECT_EQ(value, -1);
    EXPECT_EQ(bt_inorder(tree, out, 1), 0);

    bt_destroy(tree);
}

TEST(BinaryTree, OperationsOnNull)
{
    int value = 0, out[1];
    EXPECT_FALSE(bt_insert(NULL, 1));
    EXPECT_FALSE(bt_contains(NULL, 1));
    EXPECT_FALSE(bt_remove(NULL, 1));
    EXPECT_FALSE(bt_min(NULL, &value));
    EXPECT_FALSE(bt_max(NULL, &value));
    EXPECT_EQ(bt_size(NULL), 0);
    EXPECT_EQ(bt_height(NULL), 0);
    EXPECT_TRUE(bt_is_empty(NULL));
    EXPECT_EQ(bt_inorder(NULL, out, 1), 0);
    bt_clear(NULL);
}

TEST(BinaryTree, ClearThenReuse)
{
    BinaryTree* tree = MakeSampleTree();
    ASSERT_NE(tree, nullptr);

    bt_clear(tree);
    EXPECT_EQ(tree->root, nullptr);
    EXPECT_TRUE(bt_is_empty(tree));

    EXPECT_TRUE(bt_insert(tree, 10));
    EXPECT_TRUE(bt_insert(tree, 5));
    EXPECT_EQ(bt_size(tree), 2);
    EXPECT_EQ(tree->root->value, 10);
    ExpectValidBst(tree);

    bt_destroy(tree);
}

TEST(BinaryTree, StressRandomOperations)
{
    BinaryTree* tree = bt_create();
    ASSERT_NE(tree, nullptr);

    bool present[1000] = {false};
    int count = 0;

    srand(42);
    for (int i = 0; i < 10000; i++)
    {
        int op = rand() % 3;
        int value = rand() % 1000;

        if (op == 0)
        {
            ASSERT_EQ(bt_insert(tree, value), !present[value]);
            if (!present[value]) { present[value] = true; count++; }
        }
        else if (op == 1)
        {
            ASSERT_EQ(bt_remove(tree, value), present[value]);
            if (present[value]) { present[value] = false; count--; }
        }
        else
        {
            ASSERT_EQ(bt_contains(tree, value), present[value]);
        }
    }

    EXPECT_EQ(bt_size(tree), count);
    ExpectValidBst(tree);

    static int out[1000];
    int n = bt_inorder(tree, out, 1000);
    ASSERT_EQ(n, count);
    int k = 0;
    for (int v = 0; v < 1000; v++)
        if (present[v]) { EXPECT_EQ(out[k], v); k++; }

    bt_clear(tree);
    EXPECT_TRUE(bt_is_empty(tree));

    bt_destroy(tree);
}