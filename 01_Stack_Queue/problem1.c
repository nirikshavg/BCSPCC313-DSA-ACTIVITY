/*
 * Course: Data Structures and Applications (BCSPCC313)
 * Topic 1: Stack and Queue Applications - Problem 1
 * Problem Statement: Convert a multi-digit parenthesized infix expression into
 *                    postfix notation using an operator stack, then evaluate
 *                    the resulting postfix expression using an operand stack.
 * Time Complexity: O(n) where n is the length of the infix expression.
 * Space Complexity: O(n) for the operator and operand stacks.
 */

#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <math.h>

#define MAX 100

/* Operator Stack (char) */
typedef struct {
    char items[MAX];
    int top;
} CharStack;

/* Operand Stack (double) */
typedef struct {
    double items[MAX];
    int top;
} DoubleStack;

void initCharStack(CharStack *s) { s->top = -1; }
int isCharEmpty(CharStack *s) { return s->top == -1; }
void pushChar(CharStack *s, char c) { s->items[++(s->top)] = c; }
char popChar(CharStack *s) { return s->items[(s->top)--]; }
char peekChar(CharStack *s) { return s->items[s->top]; }

void initDoubleStack(DoubleStack *s) { s->top = -1; }
void pushDouble(DoubleStack *s, double val) { s->items[++(s->top)] = val; }
double popDouble(DoubleStack *s) { return s->items[(s->top)--]; }

int precedence(char op) {
    if (op == '^') return 3;
    if (op == '*' || op == '/') return 2;
    if (op == '+' || op == '-') return 1;
    return 0;
}

void infixToPostfix(const char *infix, char *postfix) {
    CharStack s;
    initCharStack(&s);
    int i = 0, k = 0;

    while (infix[i] != '\0') {
        if (isspace(infix[i])) {
            i++;
            continue;
        }
        /* Handle multi-digit operands */
        if (isdigit(infix[i])) {
            while (isdigit(infix[i])) {
                postfix[k++] = infix[i++];
            }
            postfix[k++] = ' ';
        } else if (infix[i] == '(') {
            pushChar(&s, infix[i++]);
        } else if (infix[i] == ')') {
            while (!isCharEmpty(&s) && peekChar(&s) != '(') {
                postfix[k++] = popChar(&s);
                postfix[k++] = ' ';
            }
            if (!isCharEmpty(&s)) popChar(&s); /* Discard '(' */
            i++;
        } else {
            while (!isCharEmpty(&s) && precedence(peekChar(&s)) >= precedence(infix[i])) {
                if (infix[i] == '^' && peekChar(&s) == '^') break; /* Right associative */
                postfix[k++] = popChar(&s);
                postfix[k++] = ' ';
            }
            pushChar(&s, infix[i++]);
        }
    }

    while (!isCharEmpty(&s)) {
        postfix[k++] = popChar(&s);
        postfix[k++] = ' ';
    }
    postfix[k] = '\0';
}

double evaluatePostfix(const char *postfix) {
    DoubleStack s;
    initDoubleStack(&s);
    int i = 0;

    while (postfix[i] != '\0') {
        if (isspace(postfix[i])) {
            i++;
            continue;
        }
        if (isdigit(postfix[i])) {
            double num = 0;
            while (isdigit(postfix[i])) {
                num = num * 10 + (postfix[i++] - '0');
            }
            pushDouble(&s, num);
        } else {
            double val2 = popDouble(&s);
            double val1 = popDouble(&s);
            switch (postfix[i]) {
                case '+': pushDouble(&s, val1 + val2); break;
                case '-': pushDouble(&s, val1 - val2); break;
                case '*': pushDouble(&s, val1 * val2); break;
                case '/':
                    if (val2 == 0) {
                        printf("Error: Division by zero!\n");
                        exit(1);
                    }
                    pushDouble(&s, val1 / val2);
                    break;
                case '^': pushDouble(&s, pow(val1, val2)); break;
            }
            i++;
        }
    }
    return popDouble(&s);
}

int main() {
    char infix[MAX], postfix[MAX * 2];

    printf("=== Infix to Postfix Conversion & Evaluation ===\n");
    printf("Enter an infix expression (e.g., (12 + 8) * 3 - 10 / 2): ");
    if (fgets(infix, sizeof(infix), stdin) != NULL) {
        infix[strcspn(infix, "\n")] = '\0';
        infixToPostfix(infix, postfix);
        printf("Postfix Expression : %s\n", postfix);
        printf("Evaluated Result   : %.2f\n", evaluatePostfix(postfix));
    }
    return 0;
}