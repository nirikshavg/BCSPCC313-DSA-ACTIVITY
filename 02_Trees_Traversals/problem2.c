/*
 * Course: Data Structures and Applications (BCSPCC313)
 * Topic 2: Trees and Tree Traversals - Problem 2
 * Problem Statement: Construct a binary tree and use an explicit pointer queue
 *                    to perform Level-Order (BFS) traversal while computing
 *                    height, total nodes, leaf nodes, and internal nodes.
 * Time Complexity: O(n) where n is the total number of nodes.
 * Space Complexity: O(w) for queue (worst case O(n) for a complete binary tree).
 */

#include <stdio.h>
#include <stdlib.h>

#define MAX_Q 100

typedef struct TreeNode {
    int data;
    struct TreeNode *left;
    struct TreeNode *right;
} TreeNode;

typedef struct {
    TreeNode *items[MAX_Q];
    int front, rear;
} PointerQueue;

void initQueue(PointerQueue *q) { q->front = q->rear = 0; }
int isEmpty(PointerQueue *q) { return q->front == q->rear; }
void enqueue(PointerQueue *q, TreeNode *node) { q->items[q->rear++] = node; }
TreeNode *dequeue(PointerQueue *q) { return q->items[q->front++]; }

TreeNode *createNode(int val) {
    TreeNode *n = (TreeNode *)malloc(sizeof(TreeNode));
    n->data = val;
    n->left = n->right = NULL;
    return n;
}

/* Build binary tree in level-order (-1 denotes NULL child) */
TreeNode *buildLevelOrderTree() {
    int val;
    printf("Enter root value (-1 for empty tree): ");
    scanf("%d", &val);
    if (val == -1) return NULL;

    TreeNode *root = createNode(val);
    PointerQueue q;
    initQueue(&q);
    enqueue(&q, root);

    while (!isEmpty(&q)) {
        TreeNode *curr = dequeue(&q);
        int lval, rval;

        printf("Enter left child of %d (-1 for NULL): ", curr->data);
        scanf("%d", &lval);
        if (lval != -1) {
            curr->left = createNode(lval);
            enqueue(&q, curr->left);
        }

        printf("Enter right child of %d (-1 for NULL): ", curr->data);
        scanf("%d", &rval);
        if (rval != -1) {
            curr->right = createNode(rval);
            enqueue(&q, curr->right);
        }
    }
    return root;
}

void levelOrderTraversal(TreeNode *root) {
    if (!root) {
        printf("Tree is empty.\n");
        return;
    }
    PointerQueue q;
    initQueue(&q);
    enqueue(&q, root);

    printf("Level-Order Traversal: ");
    while (!isEmpty(&q)) {
        TreeNode *curr = dequeue(&q);
        printf("%d ", curr->data);
        if (curr->left) enqueue(&q, curr->left);
        if (curr->right) enqueue(&q, curr->right);
    }
    printf("\n");
}

int getHeight(TreeNode *root) {
    if (!root) return 0;
    int lh = getHeight(root->left);
    int rh = getHeight(root->right);
    return 1 + (lh > rh ? lh : rh);
}

int countLeaves(TreeNode *root) {
    if (!root) return 0;
    if (!root->left && !root->right) return 1;
    return countLeaves(root->left) + countLeaves(root->right);
}

int countTotal(TreeNode *root) {
    if (!root) return 0;
    return 1 + countTotal(root->left) + countTotal(root->right);
}

void freeTree(TreeNode *root) {
    if (!root) return;
    freeTree(root->left);
    freeTree(root->right);
    free(root);
}

int main() {
    printf("=== Level-Order Traversal & Binary Tree Metrics ===\n");
    TreeNode *root = buildLevelOrderTree();

    printf("\n");
    levelOrderTraversal(root);

    int total = countTotal(root);
    int leaves = countLeaves(root);
    int internal = total - leaves;

    printf("Tree Height (nodes)  : %d\n", getHeight(root));
    printf("Total Nodes          : %d\n", total);
    printf("Leaf Nodes           : %d\n", leaves);
    printf("Internal Nodes       : %d\n", internal);

    freeTree(root);
    return 0;
}