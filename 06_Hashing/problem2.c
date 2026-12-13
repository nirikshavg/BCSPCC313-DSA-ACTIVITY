/*
 * Course: Data Structures and Applications (BCSPCC313)
 * Topic 6: Hashing - Problem 2
 * Problem Statement: Implement an Open-Addressing Hash Table with lazy deletion
 *                    (EMPTY, OCCUPIED, DELETED) and compare total collision probes
 *                    between Linear Probing and Quadratic Probing.
 * Time Complexity: O(1 / (1 - alpha)) average; O(M) worst case.
 * Space Complexity: O(M) where M is the fixed hash table capacity.
 */

#include <stdio.h>
#include <stdlib.h>

#define M 11

typedef enum { EMPTY, OCCUPIED, DELETED } SlotState;

typedef struct {
    int key;
    SlotState state;
} HashSlot;

void initTable(HashSlot table[]) {
    for (int i = 0; i < M; i++) {
        table[i].key = -1;
        table[i].state = EMPTY;
    }
}

int hash1(int key) {
    int h = key % M;
    return (h < 0) ? (h + M) : h;
}

/* Returns number of probes required to insert; -1 if table is full */
int insertLinear(HashSlot table[], int key) {
    int h = hash1(key);
    for (int i = 0; i < M; i++) {
        int idx = (h + i) % M;
        if (table[idx].state == EMPTY || table[idx].state == DELETED) {
            table[idx].key = key;
            table[idx].state = OCCUPIED;
            return i + 1; /* probes count */
        }
        if (table[idx].state == OCCUPIED && table[idx].key == key) {
            return i + 1;
        }
    }
    return -1;
}

/* Quadratic probing: (h(k) + i^2) mod M */
int insertQuadratic(HashSlot table[], int key) {
    int h = hash1(key);
    for (int i = 0; i < M; i++) {
        int idx = (h + i * i) % M;
        if (table[idx].state == EMPTY || table[idx].state == DELETED) {
            table[idx].key = key;
            table[idx].state = OCCUPIED;
            return i + 1;
        }
        if (table[idx].state == OCCUPIED && table[idx].key == key) {
            return i + 1;
        }
    }
    return -1;
}

int searchLinear(HashSlot table[], int key) {
    int h = hash1(key);
    for (int i = 0; i < M; i++) {
        int idx = (h + i) % M;
        if (table[idx].state == EMPTY) return -1;
        if (table[idx].state == OCCUPIED && table[idx].key == key) return idx;
    }
    return -1;
}

int deleteLinear(HashSlot table[], int key) {
    int idx = searchLinear(table, key);
    if (idx != -1) {
        table[idx].state = DELETED;
        return 1;
    }
    return 0;
}

void printTable(const char *label, HashSlot table[]) {
    printf("\n%s (M = %d):\n", label, M);
    for (int i = 0; i < M; i++) {
        printf("[%2d]: ", i);
        if (table[i].state == OCCUPIED) printf("%d\n", table[i].key);
        else if (table[i].state == DELETED) printf("<DELETED>\n");
        else printf("<EMPTY>\n");
    }
}

int main() {
    HashSlot linearTable[M], quadTable[M];
    initTable(linearTable);
    initTable(quadTable);

    int n, key;
    int totalLinearProbes = 0, totalQuadProbes = 0;

    printf("=== Open Addressing: Linear vs. Quadratic Probing (M = %d) ===\n", M);
    printf("Enter number of keys to insert (<= %d): ", M);
    scanf("%d", &n);

    printf("Enter %d integer keys: ", n);
    for (int i = 0; i < n; i++) {
        scanf("%d", &key);
        int lp = insertLinear(linearTable, key);
        int qp = insertQuadratic(quadTable, key);
        if (lp != -1) totalLinearProbes += lp;
        if (qp != -1) totalQuadProbes += qp;
    }

    printTable("Linear Probing Table", linearTable);
    printTable("Quadratic Probing Table", quadTable);

    printf("\nTotal Probes (Linear Probing)    : %d\n", totalLinearProbes);
    printf("Total Probes (Quadratic Probing) : %d\n", totalQuadProbes);

    /* Demonstrate Lazy Deletion */
    printf("\nEnter a key to delete from Linear Probing table: ");
    scanf("%d", &key);
    if (deleteLinear(linearTable, key))
        printf("Key %d marked as DELETED (lazy deletion).\n", key);
    else
        printf("Key %d not found.\n", key);

    printf("Enter a key to search in Linear Probing table: ");
    scanf("%d", &key);
    int pos = searchLinear(linearTable, key);
    if (pos != -1)
        printf("Key %d found at index [%d] past DELETED slots.\n", key, pos);
    else
        printf("Key %d not found.\n", key);

    return 0;
}