#ifndef QUEUE_H
#define QUEUE_H


#include "student.h"

#define MAX_LAYANAN 50

typedef struct {
    char nim[MAX_NIM];
    char nama[MAX_NAMA];
    char jenis_layanan[MAX_LAYANAN];
    int  nomor_antrian;
} QueueData;

typedef struct QueueNode {
    QueueData          data;
    struct QueueNode*  next;
} QueueNode;

typedef struct {
    QueueNode* front;
    QueueNode* rear;
    int        count;
    int        nextNumber;
} Queue;

/* ── Functions ────────────────────────────────────────────── */
void initQueue(Queue* q);
int  enqueue(Queue* q, const char* nim, const char* nama, const char* jenis);
int  dequeue(Queue* q, QueueData* out);
int  peekQueue(const Queue* q, QueueData* out);
int  isQueueEmpty(const Queue* q);
int  queueSize(const Queue* q);
void displayQueue(const Queue* q);
void freeQueue(Queue* q);

/* ── File I/O ─────────────────────────────────────────────── */
int saveQueueToFile(const Queue* q, const char* filename);
int loadQueueFromFile(Queue* q, const char* filename);

#endif /* QUEUE_H */
