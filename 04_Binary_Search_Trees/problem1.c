/*
 * Course: Data Structures and Applications (BCSPCC313)
 * Topic 4: Binary Search Trees (BST) - Problem 1
 * Problem Statement: Implement a dynamic Binary Search Tree supporting Insertion,
 *                    Key Search, and Deletion handling all three structural cases
 *                    (leaf node, single child, and two children via inorder successor).
 * Time Complexity: O(h) per operation (O(log n) average, O(n) worst case skewed).
 * Space Complexity: O(h) recursion call stack (O(n) for storing n tree nodes).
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
    else
        printf("Duplicate key %d ignored.\n", key);
    return root;
}

BSTNode *search(BSTNode *root, int key) {
    if (root == NULL || root->key == key) return root;
    if (key < root->key)
        return search(root->left, key);
    return search(root->right, key);
}

BSTNode *findMin(BSTNode *root) {
    while (root && root->left != NULL)
        root = root->left;
    return root;
}

BSTNode *deleteNode(BSTNode *root, int key) {
    if (root == NULL) return NULL;

    if (key < root->key) {
        root->left = deleteNode(root->left, key);
    } else if (key > root->key) {
        root->right = deleteNode(root->right, key);
    } else {
        /* Case 1: Leaf node or Case 2: One child */
        if (root->left == NULL) {
            BSTNode *temp = root->right;
            free(root);
            return temp;
        } else if (root->right == NULL) {
            BSTNode *temp = root->left;
            free(root);
            return temp;
        }
        /* Case 3: Two children -> Replace with inorder successor */
        BSTNode *succ = findMin(root->right);
        root->key = succ->key;
        root->right = deleteNode(root->right, succ->key);
    }
    return root;
}

void inorder(BSTNode *root) {
    if (!root) return;
    inorder(root->left);
    printf("%d ", root->key);
    inorder(root->right);
}

void freeBST(BSTNode *root) {
    if (!root) return;
    freeBST(root->left);
    freeBST(root->right);
    free(root);
}

int main() {
    BSTNode *root = NULL;
    int choice, val;

    printf("=== Dynamic Binary Search Tree (Insert, Search, Delete) ===\n");
    while (1) {
        printf("\n1. Insert  2. Search  3. Delete  4. Inorder Display  5. Exit\nChoice: ");
        if (scanf("%d", &choice) != 1) break;

        switch (choice) {
            case 1:
                printf("Enter key to insert: ");
                scanf("%d", &val);
                root = insert(root, val);
                break;
            case 2:
                printf("Enter key to search: ");
                scanf("%d", &val);
                printf(search(root, val) ? "Key %d FOUND in BST.\n" : "Key %d NOT found.\n", val);
                break;
            case 3:
                printf("Enter key to delete: ");
                scanf("%d", &val);
                root = deleteNode(root, val);
                printf("Deleted %d (if present).\n", val);
                break;
            case 4:
                printf("Inorder (Sorted): ");
                inorder(root);
                printf("\n");
                break;
            case 5:
                freeBST(root);
                return 0;
            default:
                printf("Invalid choice.\n");
        }
    }
    freeBST(root);
    return 0;
}