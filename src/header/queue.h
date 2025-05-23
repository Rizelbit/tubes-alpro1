#ifndef QUEUE_H
#define QUEUE_H

#define IDX_UNDEF -1
#define CAPACITY 100

typedef struct {
    int id;
    char nama[50];
} Pasien;  // Untuk antrian di ruangan

typedef struct {
    Pasien buffer[CAPACITY];
    int idxHead;
    int idxTail;
} Queue;

void createQueue(Queue *q);
int lengthQueue(Queue q);
int isEmptyQueue(Queue q);
int isFullQueue(Queue q);
void enqueue(Queue *q, Pasien val);
void dequeue(Queue *q, Pasien *val);

#endif
