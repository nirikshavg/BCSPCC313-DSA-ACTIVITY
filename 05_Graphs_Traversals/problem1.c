/*
 * Course: Data Structures and Applications (BCSPCC313)
 * Topic 5: Graphs and Graph Traversals - Problem 1
 * Problem Statement: Represent an unweighted graph using an adjacency list and use
 *                    Breadth-First Search (BFS) to find and reconstruct the shortest
 *                    path between a source vertex S and a destination vertex D.
 * Time Complexity: O(V + E) where V is vertices and E is edges.
 * Space Complexity: O(V + E) for adjacency list, queue, and tracking arrays.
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

    /* Undirected edge */
    AdjNode *n2 = (AdjNode *)malloc(sizeof(AdjNode));
    n2->dest = src;
    n2->next = g->head[dest];
    g->head[dest] = n2;
}

void bfsShortestPath(Graph *g, int src, int dest) {
    bool visited[MAX_V] = {false};
    int dist[MAX_V];
    int parent[MAX_V];

    for (int i = 0; i < g->V; i++) {
        dist[i] = -1;
        parent[i] = -1;
    }

    int queue[MAX_V];
    int front = 0, rear = 0;

    visited[src] = true;
    dist[src] = 0;
    queue[rear++] = src;

    printf("\nBFS Traversal Order from %d: ", src);
    while (front < rear) {
        int u = queue[front++];
        printf("%d ", u);

        AdjNode *temp = g->head[u];
        while (temp != NULL) {
            int v = temp->dest;
            if (!visited[v]) {
                visited[v] = true;
                dist[v] = dist[u] + 1;
                parent[v] = u;
                queue[rear++] = v;
            }
            temp = temp->next;
        }
    }
    printf("\n");

    if (!visited[dest]) {
        printf("No path exists between vertex %d and vertex %d.\n", src, dest);
        return;
    }

    /* Reconstruct path backward from dest to src */
    int path[MAX_V];
    int path_len = 0;
    for (int curr = dest; curr != -1; curr = parent[curr]) {
        path[path_len++] = curr;
    }

    printf("Shortest Distance (%d -> %d): %d edges\n", src, dest, dist[dest]);
    printf("Shortest Path             : ");
    for (int i = path_len - 1; i >= 0; i--) {
        printf("%d%s", path[i], (i > 0) ? " -> " : "\n");
    }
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
    int V, E, u, v, src, dest;

    printf("=== Unweighted Graph Shortest Path using BFS ===\n");
    printf("Enter number of vertices (0 to V-1) and edges: ");
    scanf("%d %d", &V, &E);

    Graph *g = createGraph(V);
    printf("Enter %d undirected edges (u v):\n", E);
    for (int i = 0; i < E; i++) {
        scanf("%d %d", &u, &v);
        addEdge(g, u, v);
    }

    printf("Enter source and destination vertices (S D): ");
    scanf("%d %d", &src, &dest);

    bfsShortestPath(g, src, dest);
    freeGraph(g);
    return 0;
}