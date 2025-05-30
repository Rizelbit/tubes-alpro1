#ifndef QUEUE_LL_H
#define QUEUE_LL_H

#include "user.h"

typedef struct PasienNode {
    User pasien;
    struct PasienNode *next;
} PasienNode;


typedef struct {
    PasienNode *head;
    PasienNode *tail;
    int length;
} QueueLL;

void initQueueLL(QueueLL *q);

int isEmptyLL(const QueueLL *q);

void enqueueLL(QueueLL *q, User p);

void dequeue(QueueLL *q, PasienNode *p);

int isInQueueLL(QueueLL *q, int user_id);

int lengthQueueLL(QueueLL *q);

void freeQueueLL(QueueLL *q);

#endif