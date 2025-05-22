#include "header/queue.h"

void createQueue(Queue *q) {
    q->idxHead = IDX_UNDEF;
    q->idxTail = IDX_UNDEF;
}

int lengthQueue(Queue q) {
    if (q.idxHead == IDX_UNDEF) return 0;
    if (q.idxTail >= q.idxHead)
        return q.idxTail - q.idxHead + 1;
    return CAPACITY - (q.idxHead - q.idxTail - 1);
}

int isEmptyQueue(Queue q) {
    return q.idxHead == IDX_UNDEF;
}

int isFullQueue(Queue q) {
    return lengthQueue(q) == CAPACITY;
}

void enqueue(Queue *q, Pasien val) {
    if (isFullQueue(*q)) return;
    if (isEmptyQueue(*q)) {
        q->idxHead = 0;
        q->idxTail = 0;
    } else {
        q->idxTail = (q->idxTail + 1) % CAPACITY;
    }
    q->buffer[q->idxTail] = val;
}

void dequeue(Queue *q, Pasien *val) {
    if (isEmptyQueue(*q)) return;
    *val = q->buffer[q->idxHead];
    if (q->idxHead == q->idxTail) {
        q->idxHead = IDX_UNDEF;
        q->idxTail = IDX_UNDEF;
    } else {
        q->idxHead = (q->idxHead + 1) % CAPACITY;
    }
}
