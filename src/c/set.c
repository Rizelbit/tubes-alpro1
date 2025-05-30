#include <stdlib.h>
#include <string.h>
#include "header/set.h"

/* Cr : djb2 */
unsigned int hash(const char *str) {
    unsigned int hash = 5381;
    int c;
    while ((c = *str++)) {
        hash = ((hash << 5) + hash) + c;
    }
    return hash % HASH_TABLE_SIZE;
}

void CreateSet(Set *set) {
    for (int i = 0; i < HASH_TABLE_SIZE; i++) {
        set->table[i] = NULL;
    }
}

int isInSet(Set *set, const char *val) {
    unsigned int idx = hash(val);
    SetNode *node = set->table[idx];
    while (node != NULL) {
        if (strcmp(node->key, val) == 0) {
            return 1;
        }
        node = node->next;
    }
    return 0;
}

void insertSet(Set *set, const char *val) {
    if (isInSet(set, val)) return;
    unsigned int idx = hash(val);
    SetNode *newNode = (SetNode *)malloc(sizeof(SetNode));
    if (!newNode) return;
    strcpy(newNode->key, val);
    newNode->next = set->table[idx];
    set->table[idx] = newNode;
}

void freeSet(Set *set) {
    for (int i = 0; i < HASH_TABLE_SIZE; i++) {
        SetNode *node = set->table[i];
        while (node != NULL) {
            SetNode *next = node->next;
            free(node);
            node = next;
        }
        set->table[i] = NULL;
    }
}