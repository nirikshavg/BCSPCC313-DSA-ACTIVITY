/*
 * Course: Data Structures and Applications (BCSPCC313)
 * Topic 5: Graphs and Graph Traversals - Problem 2
 * Problem Statement: Traverse an undirected graph using Depth-First Search (DFS)
 *                    to count and display all connected components and detect
 *                    whether a cycle exists in the graph.
 * Time Complexity: O(V + E) where V is vertices and E is edges.
 * Space Complexity: O(V + E) for adjacency list, visited array, and recursion stack.
 */

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX_V 100

typedef struct AdjNode {
    int dest;
    struct AdjNode *next;
} AdjNode;

typedef struct {
    int V;
    AdjNode *head[MAX_V];
} Graph;

Graph *createGraph(int V) {
    Graph *g = (Graph *)malloc(sizeof(Graph));
    g->V = V;
    for (int i = 0; i < V; i++)
        g->head[i] = NULL;
    return g;
}

void addEdge(Graph *g, int src, int dest) {
    AdjNode *n1 = (AdjNode *)malloc(sizeof(AdjNode));
    n1->dest = dest;
    n1->next = g->head[src];
    g->head[src] = n1;

    AdjNode *n2 = (AdjNode *)malloc(sizeof(AdjNode));
    n2->dest = src;
    n2->next = g->head[dest];
    g->head[dest] = n2;
}

bool dfsCycleAndComponent(Graph *g, int u, int parent, bool visited[]) {
    visited[u] = true;
    printf("%d ", u);

    bool hasCycle = false;
    AdjNode *temp = g->head[u];
    while (temp != NULL) {
        int v = temp->dest;
        if (!visited[v]) {
            if (dfsCycleAndComponent(g, v, u, visited))
                hasCycle = true;
        } else if (v != parent) {
            hasCycle = true;
        }
        temp = temp->next;
    }
    return hasCycle;
}

void analyzeGraph(Graph *g) {
    bool visited[MAX_V] = {false};
    int componentCount = 0;
    bool cycleDetected = false;

    printf("\n=== DFS Connected Components & Cycle Analysis ===\n");
    for (int i = 0; i < g->V; i++) {
        if (!visited[i]) {
            componentCount++;
            printf("Component %d: { ", componentCount);
            if (dfsCycleAndComponent(g, i, -1, visited)) {
                cycleDetected = true;
            }
            printf("}\n");
        }
    }

    printf("\nTotal Connected Components : %d\n", componentCount);
    printf("Cycle Present in Graph     : %s\n", cycleDetected ? "YES" : "NO");
}

void freeGraph(Graph *g) {
    for (int i = 0; i < g->V; i++) {
        AdjNode *curr = g->head[i];
        while (curr) {
            AdjNode *next = curr->next;
            free(curr);
            curr = next;
        }
    }
    free(g);
}

int main() {
    int V, E, u, v;

    printf("=== DFS Connected Components & Cycle Detection ===\n");
    printf("Enter number of vertices (0 to V-1) and edges: ");
    scanf("%d %d", &V, &E);

    Graph *g = createGraph(V);
    printf("Enter %d undirected edges (u v):\n", E);
    for (int i = 0; i < E; i++) {
        scanf("%d %d", &u, &v);
        addEdge(g, u, v);
    }

    analyzeGraph(g);
    freeGraph(g);
    return 0;
}