#include "stdio.h"
#include "stdlib.h"

typedef struct TreeNode {
    int key;
    struct TreeNode *left;
    struct TreeNode *right;
} TreeNode;

TreeNode *create_node(const int key);
int insert(TreeNode **root, const int key);
TreeNode *search(TreeNode *root, const int key);
int destroy(TreeNode **root);

void pre_order(TreeNode *root);
void in_order(TreeNode *root);
void post_order(TreeNode *root);

int find_min(TreeNode *root, int *val);
int find_max(TreeNode *root, int *val);

int main() {
    TreeNode *binary_tree = NULL;
    TreeNode *aux = NULL;

    int values[] = {50, 30, 70, 20, 40, 60, 80};
    int size = sizeof(values) / sizeof(values[0]);
    int val;

    for (int i = 0; i < size; i++)
        insert(&binary_tree, values[i]);

    printf("Pre-order: ");
    pre_order(binary_tree);
    printf("\n");

    printf("In-order: ");
    in_order(binary_tree);
    printf("\n");

    printf("Post-order: ");
    post_order(binary_tree);
    printf("\n\n");

    printf("Search:\n");

    aux = search(binary_tree, 40);
    if (aux != NULL)
        printf("Key found: %d\n", aux->key);
    else
        printf("Key not found.\n");

    aux = search(binary_tree, 90);
    if (aux != NULL)
        printf("Key found: %d\n", aux->key);
    else
        printf("Key not found.\n");

    printf("\n");

    if (find_min(binary_tree, &val))
        printf("Minimum: %d\n", val);

    if (find_max(binary_tree, &val))
        printf("Maximum: %d\n", val);

    printf("\n");

    printf("Destroying tree...\n");

    if (destroy(&binary_tree))
        printf("Tree destroyed successfully.\n");

    if (binary_tree == NULL)
        printf("Root: NULL\n");

    return 0;
}

TreeNode *create_node(const int key) {
    TreeNode* node = malloc(sizeof(*node));
    if (node == NULL) return NULL;

    node->key = key;
    node->left = node->right = NULL;
    return node;
}

int insert(TreeNode **root, const int key) {
    if (root == NULL) return 0;

    TreeNode *parent = NULL, *child = *root;

    while (child != NULL) {
        parent = child;
        if (child->key == key) return 0;
        else if (key > child->key) child = child->right;
        else child = child->left;
    }

    TreeNode *node = create_node(key);
    if (node == NULL) return 0;

    if (parent == NULL) *root = node;
    else if (key > parent->key) parent->right = node;
    else parent->left = node;

    return 1;
} 

TreeNode *search(TreeNode *root, const int key) {
    if (root == NULL) return NULL;

    TreeNode *aux = root;

    while (aux != NULL) {
        if (aux->key == key) return aux;
        else if (key > aux->key) aux = aux->right;
        else aux = aux->left;
    }

    return NULL;
}

int destroy(TreeNode **root) {
    if (root == NULL) return 0;

    if (*root == NULL) return 1;

    destroy(&(*root)->left);
    destroy(&(*root)->right);

    free(*root);
    *root = NULL;

    return 1;
}

void pre_order(TreeNode *root) {
    if (root == NULL) return;

    printf("%d ", root->key);
    pre_order(root->left);
    pre_order(root->right);
}

void in_order(TreeNode *root) {
    if (root == NULL) return;

    in_order(root->left);
    printf("%d ", root->key);
    in_order(root->right);
}

void post_order(TreeNode *root) {
    if (root == NULL) return;

    post_order(root->left);
    post_order(root->right);
    printf("%d ", root->key);
}

int find_min(TreeNode *root, int *val) {
    if (root == NULL || val == NULL) return 0;

    TreeNode *aux = root;

    while (aux->left != NULL)
        aux = aux->left;

    *val = aux->key;
    return 1;
}

int find_max(TreeNode *root, int *val) {
    if (root == NULL || val == NULL) return 0;

    TreeNode *aux = root;

    while (aux->right != NULL)
        aux = aux->right;

    *val = aux->key;
    return 1;
}

