#include "binary_tree.h"
#include "ds_alloc.h"
#include <cstdlib>
#include <iostream>


static void destroy_nodes(BTNode* node)
{
    if (node == NULL) return;
    destroy_nodes(node->left);
    destroy_nodes(node->right);
    free(node);
}

static int height_of(const BTNode* node)
{
    if (node == NULL) return 0;
    int hl = height_of(node->left);
    int hr = height_of(node->right);
    return 1 + (hl > hr ? hl : hr);
}


static void traverse(const BTNode* node, int order, int* out, int capacity, int* count)
{
    if (node == NULL || *count >= capacity) return;

    if (order == 1 && *count < capacity) out[(*count)++] = node->value;
    traverse(node->left, order, out, capacity, count);
    if (order == 0 && *count < capacity) out[(*count)++] = node->value;
    traverse(node->right, order, out, capacity, count);
    if (order == 2 && *count < capacity) out[(*count)++] = node->value;
}

static BTNode* remove_node(BTNode* node, int value, bool* removed)
{
    if (node == NULL) return NULL; 

    if (value < node->value)
    {
        node->left = remove_node(node->left, value, removed);
        return node;
    }
    if (value > node->value)
    {
        node->right = remove_node(node->right, value, removed);
        return node;
    }

    if (node->left == NULL || node->right == NULL)
    {
        BTNode* child = (node->left != NULL) ? node->left : node->right;
        free(node);
        *removed = true;
        return child;
    }

    BTNode* successor = node->right;
    while (successor->left != NULL) successor = successor->left;
    node->value = successor->value;
    node->right = remove_node(node->right, successor->value, removed);
    return node;
}

static int run_traversal(const BinaryTree* tree, int order, int* out, int capacity)
{
    if (tree == NULL || out == NULL || capacity <= 0) return 0;
    int count = 0;
    traverse(tree->root, order, out, capacity, &count);
    return count;
}

static void print_inorder(const BTNode* node)
{
    if (node == NULL) return;
    print_inorder(node->left);
    std::cout << node->value << " ";
    print_inorder(node->right);
}

// ---------- API publique ----------

BinaryTree* bt_create()
{
    BinaryTree* tree = (BinaryTree*)ds_malloc(sizeof(BinaryTree));
    if (tree == NULL) return NULL;
    tree->root = NULL;
    tree->size = 0;
    return tree;
}

void bt_destroy(BinaryTree* tree)
{
    if (tree == NULL) return;
    destroy_nodes(tree->root);
    free(tree);
}

bool bt_insert(BinaryTree* tree, int value)
{
    if (tree == NULL) return false;

    BTNode** link = &tree->root;
    while (*link != NULL)
    {
        if (value == (*link)->value) return false;   // doublon refusé
        link = (value < (*link)->value) ? &(*link)->left : &(*link)->right;
    }

    BTNode* node = (BTNode*)ds_malloc(sizeof(BTNode));
    if (node == NULL) return false;
    node->value = value;
    node->left = NULL;
    node->right = NULL;

    *link = node;
    tree->size++;
    return true;
}

bool bt_contains(const BinaryTree* tree, int value)
{
    if (tree == NULL) return false;

    const BTNode* current = tree->root;
    while (current != NULL)
    {
        if (value == current->value) return true;
        current = (value < current->value) ? current->left : current->right;
    }
    return false;
}

bool bt_remove(BinaryTree* tree, int value)
{
    if (tree == NULL) return false;
    bool removed = false;
    tree->root = remove_node(tree->root, value, &removed);
    if (removed) tree->size--;
    return removed;
}

bool bt_min(const BinaryTree* tree, int* out)
{
    if (tree == NULL || out == NULL || tree->root == NULL) return false;
    const BTNode* current = tree->root;
    while (current->left != NULL) current = current->left; 
    *out = current->value;
    return true;
}

bool bt_max(const BinaryTree* tree, int* out)
{
    if (tree == NULL || out == NULL || tree->root == NULL) return false;
    const BTNode* current = tree->root;
    while (current->right != NULL) current = current->right; 
    *out = current->value;
    return true;
}

int bt_size(const BinaryTree* tree)
{
    if (tree == NULL) return 0;
    return tree->size;
}

int bt_height(const BinaryTree* tree)
{
    if (tree == NULL) return 0;
    return height_of(tree->root);
}

bool bt_is_empty(const BinaryTree* tree)
{
    if (tree == NULL) return true;
    return tree->size == 0;
}

void bt_clear(BinaryTree* tree)
{
    if (tree == NULL) return;
    destroy_nodes(tree->root);
    tree->root = NULL;
    tree->size = 0;
}

int bt_inorder(const BinaryTree* tree, int* out, int capacity)   { return run_traversal(tree, 0, out, capacity); }
int bt_preorder(const BinaryTree* tree, int* out, int capacity)  { return run_traversal(tree, 1, out, capacity); }
int bt_postorder(const BinaryTree* tree, int* out, int capacity) { return run_traversal(tree, 2, out, capacity); }

void bt_print_inorder(const BinaryTree* tree)
{
    if (tree == NULL) return;
    print_inorder(tree->root);
    std::cout << "\n";
}
