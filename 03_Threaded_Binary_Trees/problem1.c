/*
 * Course: Data Structures and Applications (BCSPCC313)
 * Topic 3: Threaded Binary Trees - Problem 1
 * Problem Statement: Implement an Inorder Double-Threaded Binary Search Tree
 *                    using boolean thread flags (lthread, rthread) and perform
 *                    stack-free, recursion-free Inorder traversal.
 * Time Complexity: O(h) per insertion (O(log n) average, O(n) skewed); O(n) traversal.
 * Space Complexity: O(1) auxiliary space for traversal (O(n) for tree nodes).
 */

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

typedef struct TNode {
    int key;
    struct TNode *left;
    struct TNode *right;
    bool lthread; /* true if left points to inorder predecessor */
    bool rthread; /* true if right points to inorder successor */
} TNode;

TNode *createNode(int key) {
    TNode *node = (TNode *)malloc(sizeof(TNode));
    node->key = key;
    node->left = NULL;
    node->right = NULL;
    node->lthread = true;
    node->rthread = true;
    return node;
}

TNode *insert(TNode *root, int key) {
    TNode *curr = root;
    TNode *parent = NULL;

    while (curr != NULL) {
        if (key == curr->key) {
            printf("Duplicate key %d ignored.\n", key);
            return root;
        }
        parent = curr;
        if (key < curr->key) {
            if (!curr->lthread)
                curr = curr->left;
            else
                break;
        } else {
            if (!curr->rthread)
                curr = curr->right;
            else
                break;
        }
    }

    TNode *newNode = createNode(key);
    if (parent == NULL) {
        root = newNode;
    } else if (key < parent->key) {
        newNode->left = parent->left;
        newNode->right = parent;
        parent->lthread = false;
        parent->left = newNode;
    } else {
        newNode->left = parent;
        newNode->right = parent->right;
        parent->rthread = false;
        parent->right = newNode;
    }
    return root;
}

TNode *inorderSuccessor(TNode *ptr) {
    if (ptr->rthread)
        return ptr->right;
    ptr = ptr->right;
    while (!ptr->lthread)
        ptr = ptr->left;
    return ptr;
}

/* Stack-free and recursion-free Inorder Traversal */
void inorderTraversal(TNode *root) {
    if (root == NULL) {
        printf("Threaded Tree is empty.\n");
        return;
    }
    TNode *curr = root;
    while (!curr->lthread)
        curr = curr->left;

    printf("Threaded Inorder Traversal (O(1) space): ");
    while (curr != NULL) {
        printf("%d ", curr->key);
        curr = inorderSuccessor(curr);
    }
    printf("\n");
}

void freeThreadedTree(TNode *root) {
    if (!root) return;
    if (!root->lthread) freeThreadedTree(root->left);
    if (!root->rthread) freeThreadedTree(root->right);
    free(root);
}

int main() {
    TNode *root = NULL;
    int n, key;

    printf("=== Inorder Double-Threaded Binary Search Tree ===\n");
    printf("Enter number of keys to insert: ");
    scanf("%d", &n);

    printf("Enter %d integer keys: ", n);
    for (int i = 0; i < n; i++) {
        scanf("%d", &key);
        root = insert(root, key);
    }

    inorderTraversal(root);
    freeThreadedTree(root);
    return 0;
}