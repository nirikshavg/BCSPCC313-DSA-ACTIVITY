/*
 * Course: Data Structures and Applications (BCSPCC313)
 * Topic 1: Stack and Queue Applications - Problem 2
 * Problem Statement: Simulate a CPU Round-Robin Job Scheduler using a Circular
 *                    Queue with a fixed time quantum q, computing completion,
 *                    turnaround, and waiting times for each process.
 * Time Complexity: O(N * ceil(B_max / q)) total scheduling steps; O(1) per enqueue/dequeue.
 * Space Complexity: O(N) for storing N processes in the circular queue.
 */

#include <stdio.h>
#include <stdlib.h>

#define MAX_PROCS 50

typedef struct {
    int pid;
    int burst_time;
    int remaining_time;
    int completion_time;
    int turnaround_time;
    int waiting_time;
} Process;

typedef struct {
    Process queue[MAX_PROCS];
    int front;
    int rear;
    int count;
} CircularQueue;

void initQueue(CircularQueue *q) {
    q->front = 0;
    q->rear = -1;
    q->count = 0;
}

int isEmpty(CircularQueue *q) { return q->count == 0; }
int isFull(CircularQueue *q) { return q->count == MAX_PROCS; }

void enqueue(CircularQueue *q, Process p) {
    if (isFull(q)) {
        printf("Queue Overflow!\n");
        return;
    }
    q->rear = (q->rear + 1) % MAX_PROCS;
    q->queue[q->rear] = p;
    q->count++;
}

Process dequeue(CircularQueue *q) {
    Process p = q->queue[q->front];
    q->front = (q->front + 1) % MAX_PROCS;
    q->count--;
    return p;
}

int main() {
    CircularQueue cq;
    initQueue(&cq);

    int n, quantum;
    Process completed[MAX_PROCS];
    int completed_count = 0;

    printf("=== CPU Round-Robin Scheduler (Circular Queue) ===\n");
    printf("Enter number of processes: ");
    scanf("%d", &n);
    printf("Enter Time Quantum (q): ");
    scanf("%d", &quantum);

    for (int i = 0; i < n; i++) {
        Process p;
        p.pid = i + 1;
        printf("Enter Burst Time for Process P%d: ", p.pid);
        scanf("%d", &p.burst_time);
        p.remaining_time = p.burst_time;
        enqueue(&cq, p);
    }

    int current_time = 0;
    printf("\nExecution Order: ");
    while (!isEmpty(&cq)) {
        Process curr = dequeue(&cq);
        int exec_time = (curr.remaining_time > quantum) ? quantum : curr.remaining_time;

        printf("[P%d: %d->%d] ", curr.pid, current_time, current_time + exec_time);
        current_time += exec_time;
        curr.remaining_time -= exec_time;

        if (curr.remaining_time > 0) {
            enqueue(&cq, curr);
        } else {
            curr.completion_time = current_time;
            curr.turnaround_time = curr.completion_time; /* Arrival time = 0 */
            curr.waiting_time = curr.turnaround_time - curr.burst_time;
            completed[completed_count++] = curr;
        }
    }

    double total_tat = 0, total_wt = 0;
    printf("\n\nPID\tBurst\tCompletion\tTurnaround\tWaiting\n");
    for (int i = 0; i < completed_count; i++) {
        printf("P%d\t%d\t%d\t\t%d\t\t%d\n",
               completed[i].pid,
               completed[i].burst_time,
               completed[i].completion_time,
               completed[i].turnaround_time,
               completed[i].waiting_time);
        total_tat += completed[i].turnaround_time;
        total_wt += completed[i].waiting_time;
    }

    printf("\nAverage Turnaround Time: %.2f\n", total_tat / n);
    printf("Average Waiting Time   : %.2f\n", total_wt / n);
    return 0;
}