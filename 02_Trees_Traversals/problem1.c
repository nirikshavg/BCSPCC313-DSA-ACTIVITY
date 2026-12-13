/*
 * Course: Data Structures and Applications (BCSPCC313)
 * Topic 2: Trees and Tree Traversals - Problem 1
 * Problem Statement: Construct a binary expression tree from a postfix expression
 *                    using a node-pointer stack, display Inorder, Preorder, and
 *                    Postorder traversals, and recursively evaluate the tree.
 * Time Complexity: O(n) for tree construction, each traversal, and evaluation.
 * Space Complexity: O(n) for tree nodes, pointer stack, and recursion call stack.
 */

#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <math.h>

#define MAX 100

typedef struct Node {
    char token[16];
    int is_operator;
    struct Node *left;
    struct Node *right;
} Node;

typedef struct {
    Node *items[MAX];
    int top;
} NodeStack;

void initStack(NodeStack *s) { s->top = -1; }
void push(NodeStack *s, Node *node) { s->items[++(s->top)] = node; }
Node *pop(NodeStack *s) { return s->items[(s->top)--]; }

Node *createNode(const char *tok, int is_op) {
    Node *newNode = (Node *)malloc(sizeof(Node));
    strcpy(newNode->token, tok);
    newNode->is_operator = is_op;
    newNode->left = newNode->right = NULL;
    return newNode;
}

int isOperatorToken(const char *tok) {
    return (strlen(tok) == 1 &&
           (tok[0] == '+' || tok[0] == '-' || tok[0] == '*' || tok[0] == '/' || tok[0] == '^'));
}

Node *buildExpressionTree(char *postfix) {
    NodeStack s;
    initStack(&s);

    char *tok = strtok(postfix, " \t\n");
    while (tok != NULL) {
        if (isOperatorToken(tok)) {
            Node *opNode = createNode(tok, 1);
            opNode->right = pop(&s);
            opNode->left = pop(&s);
            push(&s, opNode);
        } else {
            push(&s, createNode(tok, 0));
        }
        tok = strtok(NULL, " \t\n");
    }
    return pop(&s);
}

void inorder(Node *root) {
    if (!root) return;
    if (root->is_operator) printf("( ");
    inorder(root->left);
    printf("%s ", root->token);
    inorder(root->right);
    if (root->is_operator) printf(") ");
}

void preorder(Node *root) {
    if (!root) return;
    printf("%s ", root->token);
    preorder(root->left);
    preorder(root->right);
}

void postorder(Node *root) {
    if (!root) return;
    postorder(root->left);
    postorder(root->right);
    printf("%s ", root->token);
}

double evaluate(Node *root) {
    if (!root) return 0;
    if (!root->is_operator) return atof(root->token);

    double lval = evaluate(root->left);
    double rval = evaluate(root->right);

    switch (root->token[0]) {
        case '+': return lval + rval;
        case '-': return lval - rval;
        case '*': return lval * rval;
        case '/': return (rval != 0) ? (lval / rval) : 0;
        case '^': return pow(lval, rval);
    }
    return 0;
}

void freeTree(Node *root) {
    if (!root) return;
    freeTree(root->left);
    freeTree(root->right);
    free(root);
}

int main() {
    char postfix[MAX * 2];

    printf("=== Expression Tree Construction & Traversal ===\n");
    printf("Enter space-separated postfix expression (e.g., 12 8 + 3 * 10 2 / -): ");
    if (fgets(postfix, sizeof(postfix), stdin) != NULL) {
        Node *root = buildExpressionTree(postfix);

        printf("\nInorder Traversal (Infix)   : ");
        inorder(root);
        printf("\nPreorder Traversal (Prefix) : ");
        preorder(root);
        printf("\nPostorder Traversal         : ");
        postorder(root);
        printf("\nEvaluated Tree Result       : %.2f\n", evaluate(root));

        freeTree(root);
    }
    return 0;
}