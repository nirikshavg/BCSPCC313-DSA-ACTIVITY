/*
 * Course: Data Structures and Applications (BCSPCC313)
 * Topic 6: Hashing - Problem 1
 * Problem Statement: Implement a Hash Table with Separate Chaining using the division
 *                    method h(k) = k mod M and singly linked lists at each bucket
 *                    to support Insert, Search, Delete, and Display operations.
 * Time Complexity: O(1 + alpha) average where alpha = n/M; O(n) worst case.
 * Space Complexity: O(M + n) where M is table size and n is number of stored keys.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TABLE_SIZE 7

typedef struct HashNode {
    int key;
    char name[50];
    struct HashNode *next;
} HashNode;

HashNode *hashTable[TABLE_SIZE];

int hashFunction(int key) {
    int h = key % TABLE_SIZE;
    return (h < 0) ? (h + TABLE_SIZE) : h;
}

void initTable() {
    for (int i = 0; i < TABLE_SIZE; i++) {
        hashTable[i] = NULL;
    }
}

void insertRecord(int key, const char *name) {
    int index = hashFunction(key);
    HashNode *curr = hashTable[index];

    /* Update name if key already exists */
    while (curr != NULL) {
        if (curr->key == key) {
            strcpy(curr->name, name);
            printf("Updated existing key %d at bucket [%d].\n", key, index);
            return;
        }
        curr = curr->next;
    }

    HashNode *newNode = (HashNode *)malloc(sizeof(HashNode));
    newNode->key = key;
    strcpy(newNode->name, name);
    newNode->next = hashTable[index];
    hashTable[index] = newNode;
    printf("Inserted (%d, %s) at bucket [%d].\n", key, name, index);
}

HashNode *searchRecord(int key) {
    int index = hashFunction(key);
    HashNode *curr = hashTable[index];
    while (curr != NULL) {
        if (curr->key == key) return curr;
        curr = curr->next;
    }
    return NULL;
}

void deleteRecord(int key) {
    int index = hashFunction(key);
    HashNode *curr = hashTable[index];
    HashNode *prev = NULL;

    while (curr != NULL) {
        if (curr->key == key) {
            if (prev == NULL)
                hashTable[index] = curr->next;
            else
                prev->next = curr->next;
            free(curr);
            printf("Deleted key %d from bucket [%d].\n", key, index);
            return;
        }
        prev = curr;
        curr = curr->next;
    }
    printf("Key %d not found for deletion.\n", key);
}

void displayTable() {
    printf("\n--- Separate Chaining Hash Table (M = %d) ---\n", TABLE_SIZE);
    for (int i = 0; i < TABLE_SIZE; i++) {
        printf("Bucket [%d]: ", i);
        HashNode *curr = hashTable[i];
        while (curr != NULL) {
            printf("(%d: %s) -> ", curr->key, curr->name);
            curr = curr->next;
        }
        printf("NULL\n");
    }
}

void freeTable() {
    for (int i = 0; i < TABLE_SIZE; i++) {
        HashNode *curr = hashTable[i];
        while (curr != NULL) {
            HashNode *temp = curr;
            curr = curr->next;
            free(temp);
        }
        hashTable[i] = NULL;
    }
}

int main() {
    initTable();
    int choice, key;
    char name[50];

    printf("=== Hash Table with Separate Chaining ===\n");
    while (1) {
        printf("\n1. Insert  2. Search  3. Delete  4. Display  5. Exit\nChoice: ");
        if (scanf("%d", &choice) != 1) break;

        switch (choice) {
            case 1:
                printf("Enter Student ID (int) and Name: ");
                scanf("%d %49s", &key, name);
                insertRecord(key, name);
                break;
            case 2:
                printf("Enter Student ID to search: ");
                scanf("%d", &key);
                HashNode *res = searchRecord(key);
                if (res)
                    printf("Found: ID = %d, Name = %s (Bucket [%d])\n", res->key, res->name, hashFunction(key));
                else
                    printf("Student ID %d not found.\n", key);
                break;
            case 3:
                printf("Enter Student ID to delete: ");
                scanf("%d", &key);
                deleteRecord(key);
                break;
            case 4:
                displayTable();
                break;
            case 5:
                freeTable();
                return 0;
            default:
                printf("Invalid choice.\n");
        }
    }
    freeTable();
    return 0;
}