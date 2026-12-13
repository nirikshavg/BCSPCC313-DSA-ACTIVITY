/*
 * Course: Data Structures and Applications (BCSPCC313)
 * Topic 7: Leftist Trees - Problem 1
 * Problem Statement: Implement a height-biased Min-Leftist Heap using null-path-length
 *                    (npl) tracking, supporting Meld, Insert, Find-Min, and Delete-Min
 *                    operations in logarithmic time.
 * Time Complexity: O(log n) for meld, insert, and deleteMin; O(1) for findMin.
 * Space Complexity: O(log n) recursion stack for meld; O(n) for storing n heap nodes.
 */

#include <stdio.h>
#include <stdlib.h>

typedef struct LeftistNode {
    int key;
    int npl; /* Null Path Length (shortest distance to an external NULL node) */
    struct LeftistNode *left;
    struct LeftistNode *right;
} LeftistNode;

LeftistNode *createNode(int key) {
    LeftistNode *node = (LeftistNode *)malloc(sizeof(LeftistNode));
    node->key = key;
    node->npl = 0;
    node->left = node->right = NULL;
    return node;
}

int getNPL(LeftistNode *node) {
    return (node == NULL) ? -1 : node->npl;
}

void swapChildren(LeftistNode *node) {
    LeftistNode *temp = node->left;
    node->left = node->right;
    node->right = temp;
}

/* Core O(log n) Meld operation preserving Min-Heap & Leftist properties */
LeftistNode *meld(LeftistNode *h1, LeftistNode *h2) {
    if (h1 == NULL) return h2;
    if (h2 == NULL) return h1;

    /* Ensure h1 has the smaller root key */
    if (h1->key > h2->key) {
        LeftistNode *temp = h1;
        h1 = h2;
        h2 = temp;
    }

    /* Recursively meld right spine of h1 with h2 */
    h1->right = meld(h1->right, h2);

    /* Enforce Leftist property: npl(left) >= npl(right) */
    if (getNPL(h1->left) < getNPL(h1->right)) {
        swapChildren(h1);
    }

    h1->npl = getNPL(h1->right) + 1;
    return h1;
}

LeftistNode *insert(LeftistNode *root, int key) {
    LeftistNode *newNode = createNode(key);
    return meld(root, newNode);
}

LeftistNode *deleteMin(LeftistNode *root, int *minKey) {
    if (root == NULL) return NULL;
    *minKey = root->key;
    LeftistNode *leftSub = root->left;
    LeftistNode *rightSub = root->right;
    free(root);
    return meld(leftSub, rightSub);
}

void inorderPrint(LeftistNode *root) {
    if (!root) return;
    inorderPrint(root->left);
    printf("%d(npl=%d) ", root->key, root->npl);
    inorderPrint(root->right);
}

void freeLeftistTree(LeftistNode *root) {
    if (!root) return;
    freeLeftistTree(root->left);
    freeLeftistTree(root->right);
    free(root);
}

int main() {
    LeftistNode *root = NULL;
    int choice, val, minVal;

    printf("=== Min-Leftist Heap (Meld, Insert, Delete-Min) ===\n");
    while (1) {
        printf("\n1. Insert  2. Find-Min  3. Delete-Min  4. Display (Inorder + NPL)  5. Exit\nChoice: ");
        if (scanf("%d", &choice) != 1) break;

        switch (choice) {
            case 1:
                printf("Enter key to insert: ");
                scanf("%d", &val);
                root = insert(root, val);
                printf("Inserted %d.\n", val);
                break;
            case 2:
                if (root)
                    printf("Minimum Key: %d (Root NPL = %d)\n", root->key, root->npl);
                else
                    printf("Heap is empty.\n");
                break;
            case 3:
                if (root) {
                    root = deleteMin(root, &minVal);
                    printf("Extracted Minimum Key: %d\n", minVal);
                } else {
                    printf("Heap is empty.\n");
                }
                break;
            case 4:
                if (root) {
                    printf("Inorder [Key(npl)]: ");
                    inorderPrint(root);
                    printf("\n");
                } else {
                    printf("Heap is empty.\n");
                }
                break;
            case 5:
                freeLeftistTree(root);
                return 0;
            default:
                printf("Invalid choice.\n");
        }
    }
    freeLeftistTree(root);
    return 0;
}