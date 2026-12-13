/*
 * Course: Data Structures and Applications (BCSPCC313)
 * Topic 3: Threaded Binary Trees - Problem 2
 * Problem Statement: Locate any given key in a double-threaded binary search tree
 *                    and find its exact Inorder Predecessor and Inorder Successor
 *                    directly using thread links without parent pointers or recursion.
 * Time Complexity: O(h) for search, predecessor, and successor lookup.
 * Space Complexity: O(1) auxiliary space.
 */

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

typedef struct TNode {
    int key;
    struct TNode *left;
    struct TNode *right;
    bool lthread;
    bool rthread;
} TNode;

TNode *createNode(int key) {
    TNode *node = (TNode *)malloc(sizeof(TNode));
    node->key = key;
    node->left = node->right = NULL;
    node->lthread = node->rthread = true;
    return node;
}

TNode *insert(TNode *root, int key) {
    TNode *curr = root, *parent = NULL;
    while (curr != NULL) {
        if (key == curr->key) return root;
        parent = curr;
        if (key < curr->key) {
            if (!curr->lthread) curr = curr->left;
            else break;
        } else {
            if (!curr->rthread) curr = curr->right;
            else break;
        }
    }

    TNode *newNode = createNode(key);
    if (!parent) {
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

TNode *search(TNode *root, int key) {
    TNode *curr = root;
    while (curr != NULL) {
        if (key == curr->key) return curr;
        if (key < curr->key) {
            if (!curr->lthread) curr = curr->left;
            else return NULL;
        } else {
            if (!curr->rthread) curr = curr->right;
            else return NULL;
        }
    }
    return NULL;
}

TNode *getInorderSuccessor(TNode *node) {
    if (node->rthread) return node->right;
    TNode *curr = node->right;
    while (!curr->lthread) curr = curr->left;
    return curr;
}

TNode *getInorderPredecessor(TNode *node) {
    if (node->lthread) return node->left;
    TNode *curr = node->left;
    while (!curr->rthread) curr = curr->right;
    return curr;
}

void freeThreadedTree(TNode *root) {
    if (!root) return;
    if (!root->lthread) freeThreadedTree(root->left);
    if (!root->rthread) freeThreadedTree(root->right);
    free(root);
}

int main() {
    TNode *root = NULL;
    int keys[] = {50, 30, 70, 20, 40, 60, 80};
    int n = sizeof(keys) / sizeof(keys[0]);

    for (int i = 0; i < n; i++) {
        root = insert(root, keys[i]);
    }

    printf("=== Inorder Predecessor & Successor in Double-Threaded BST ===\n");
    printf("Pre-loaded Tree Keys: 50, 30, 70, 20, 40, 60, 80\n");

    int target;
    printf("Enter key to inspect: ");
    scanf("%d", &target);

    TNode *found = search(root, target);
    if (!found) {
        printf("Key %d not found in the threaded tree.\n", target);
    } else {
        TNode *pred = getInorderPredecessor(found);
        TNode *succ = getInorderSuccessor(found);

        printf("Target Node        : %d\n", found->key);
        printf("Inorder Predecessor: %s", pred ? "" : "None (Minimum Key)\n");
        if (pred) printf("%d (via %s)\n", pred->key, found->lthread ? "left thread" : "left subtree");

        printf("Inorder Successor  : %s", succ ? "" : "None (Maximum Key)\n");
        if (succ) printf("%d (via %s)\n", succ->key, found->rthread ? "right thread" : "right subtree");
    }

    freeThreadedTree(root);
    return 0;
}