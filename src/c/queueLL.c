#include <stdlib.h>
#include <string.h>
#include "header/queueLL.h"

void initQueueLL(QueueLL *q){
    q->head = NULL;
    q->tail = NULL;
    q->length = 0;
}

int isEmptyLL(const QueueLL *q) {
    return (q->length == 0);
}

void enqueueLL(QueueLL *q, User p) {
    if (p.id <= 0 || strlen(p.username) == 0) return;

    PasienNode *newNode = (PasienNode *)malloc(sizeof(PasienNode));
    newNode->pasien = p;
    newNode->next = NULL;

    if (q->tail == NULL) {
        q->head = q->tail = newNode;
    } else {
        q->tail->next = newNode;
        q->tail = newNode;
    }
    q->length++;
}

void dequeue(QueueLL *q, PasienNode *p) {
    if (isEmptyLL(q)) return;

    PasienNode *temp = q->head;
    *p = *temp;  // salin konten node
    q->head = q->head->next;
    if (q->head == NULL) {
        q->tail = NULL;
    }
    free(temp);
    q->length--;
}

int isInQueueLL(QueueLL *q, int user_id){
    PasienNode *curr = q->head;
    while (curr != NULL){
        if (curr->pasien.id == user_id) return 1;
            curr = curr->next;
    }
    return 0;
}

int lengthQueueLL(QueueLL *q){
    return q->length;
}

void freeQueueLL(QueueLL *q){
    PasienNode *curr = q->head;
    while (curr != NULL){
        PasienNode *temp = curr;
        curr = curr->next;
        free(temp);
    }
    q->head = q->tail = NULL;
    q->length = 0;
}