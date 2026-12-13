/*
 * Course: Data Structures and Applications (BCSPCC313)
 * Topic 7: Leftist Trees - Problem 2
 * Problem Statement: Maintain two independent Min-Leftist priority queues representing
 *                    separate task/triage pools, merge them in logarithmic time using
 *                    Meld, and extract all tasks in strict priority order.
 * Time Complexity: O(log(n1 + n2)) for merging two queues; O(log n) per extraction.
 * Space Complexity: O(n1 + n2) for storing all tasks across both priority queues.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct TaskNode {
    int priority; /* Lower value = higher urgency */
    char taskName[40];
    int npl;
    struct TaskNode *left;
    struct TaskNode *right;
} TaskNode;

TaskNode *createTask(int priority, const char *name) {
    TaskNode *node = (TaskNode *)malloc(sizeof(TaskNode));
    node->priority = priority;
    strcpy(node->taskName, name);
    node->npl = 0;
    node->left = node->right = NULL;
    return node;
}

int getNPL(TaskNode *node) {
    return (node == NULL) ? -1 : node->npl;
}

TaskNode *meldTasks(TaskNode *h1, TaskNode *h2) {
    if (h1 == NULL) return h2;
    if (h2 == NULL) return h1;

    if (h1->priority > h2->priority) {
        TaskNode *temp = h1;
        h1 = h2;
        h2 = temp;
    }

    h1->right = meldTasks(h1->right, h2);

    if (getNPL(h1->left) < getNPL(h1->right)) {
        TaskNode *temp = h1->left;
        h1->left = h1->right;
        h1->right = temp;
    }

    h1->npl = getNPL(h1->right) + 1;
    return h1;
}

TaskNode *enqueueTask(TaskNode *heap, int priority, const char *name) {
    return meldTasks(heap, createTask(priority, name));
}

TaskNode *extractMinTask(TaskNode *heap, TaskNode *outTask) {
    if (heap == NULL) return NULL;
    *outTask = *heap;
    TaskNode *mergedChildren = meldTasks(heap->left, heap->right);
    free(heap);
    return mergedChildren;
}

int main() {
    TaskNode *queueA = NULL;
    TaskNode *queueB = NULL;
    int n1, n2, prio;
    char name[40];

    printf("=== Priority Queue Merge using Min-Leftist Trees ===\n");

    printf("\nEnter number of tasks in Queue A: ");
    scanf("%d", &n1);
    for (int i = 0; i < n1; i++) {
        printf("Queue A Task %d (priority task_name): ", i + 1);
        scanf("%d %39s", &prio, name);
        queueA = enqueueTask(queueA, prio, name);
    }

    printf("\nEnter number of tasks in Queue B: ");
    scanf("%d", &n2);
    for (int i = 0; i < n2; i++) {
        printf("Queue B Task %d (priority task_name): ", i + 1);
        scanf("%d %39s", &prio, name);
        queueB = enqueueTask(queueB, prio, name);
    }

    printf("\nMerging Queue A and Queue B in O(log(n1 + n2)) time...\n");
    TaskNode *mergedQueue = meldTasks(queueA, queueB);

    printf("\n--- Merged Dispatch Order (Highest Priority First) ---\n");
    int rank = 1;
    TaskNode top;
    while (mergedQueue != NULL) {
        mergedQueue = extractMinTask(mergedQueue, &top);
        printf("%d. [Priority %d] %s\n", rank++, top.priority, top.taskName);
    }

    return 0;
}