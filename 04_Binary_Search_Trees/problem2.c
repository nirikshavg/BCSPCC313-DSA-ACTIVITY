/*
 * Course: Data Structures and Applications (BCSPCC313)
 * Topic 4: Binary Search Trees (BST) - Problem 2
 * Problem Statement: Traverse a Binary Search Tree to find the k-th smallest
 *                    element and print all keys lying within a given range [L, R]
 *                    in sorted order using pruned traversal.
 * Time Complexity: O(h + k) for k-th smallest; O(h + m) for m keys in range [L, R].
 * Space Complexity: O(h) recursion call stack.
 */

#include <stdio.h>
#include <stdlib.h>

typedef struct BSTNode {
    int key;
    struct BSTNode *left;
    struct BSTNode *right;
} BSTNode;

BSTNode *createNode(int key) {
    BSTNode *node = (BSTNode *)malloc(sizeof(BSTNode));
    node->key = key;
    node->left = node->right = NULL;
    return node;
}

BSTNode *insert(BSTNode *root, int key) {
    if (root == NULL) return createNode(key);
    if (key < root->key)
        root->left = insert(root->left, key);
    else if (key > root->key)
        root->right = insert(root->right, key);
    return root;
}

void findKthSmallest(BSTNode *root, int k, int *count, int *result) {
    if (root == NULL || *count >= k) return;

    findKthSmallest(root->left, k, count, result);

    (*count)++;
    if (*count == k) {
        *result = root->key;
        return;
    }

    findKthSmallest(root->right, k, count, result);
}

void printRange(BSTNode *root, int L, int R) {
    if (root == NULL) return;

    if (L < root->key)
        printRange(root->left, L, R);

    if (L <= root->key && root->key <= R)
        printf("%d ", root->key);

    if (R > root->key)
        printRange(root->right, L, R);
}

void freeBST(BSTNode *root) {
    if (!root) return;
    freeBST(root->left);
    freeBST(root->right);
    free(root);
}

int main() {
    BSTNode *root = NULL;
    int n, val, k, L, R;

    printf("=== BST K-th Smallest Element & Range Query [L, R] ===\n");
    printf("Enter number of elements to insert: ");
    scanf("%d", &n);

    printf("Enter %d integer keys: ", n);
    for (int i = 0; i < n; i++) {
        scanf("%d", &val);
        root = insert(root, val);
    }

    printf("Enter k (1 to %d) for k-th smallest element: ", n);
    scanf("%d", &k);
    int count = 0, result = -1;
    findKthSmallest(root, k, &count, &result);
    if (k >= 1 && k <= n)
        printf("%d-th Smallest Element: %d\n", k, result);
    else
        printf("Invalid k value.\n");

    printf("Enter range L and R: ");
    scanf("%d %d", &L, &R);
    printf("Keys in range [%d, %d]: ", L, R);
    printRange(root, L, R);
    printf("\n");

    freeBST(root);
    return 0;
}