#ifndef STACK_H
#define STACK_H


#include "student.h"

#define MAX_MATKUL 50
#define MAX_AKSI   10
#define MAX_WAKTU  25

typedef struct {
    char nim[MAX_NIM];
    char nama[MAX_NAMA];
    char mata_kuliah[MAX_MATKUL];
    int  sks;
    char aksi[MAX_AKSI];
    char waktu[MAX_WAKTU];
} KRSChange;

typedef struct StackNode {
    KRSChange          data;
    struct StackNode*  next;
} StackNode;

typedef struct {
    StackNode* top;
    int        count;
} Stack;

/* ── Functions ────────────────────────────────────────────── */
void initStack(Stack* s);
void push(Stack* s, KRSChange change);
int  pop(Stack* s, KRSChange* out);
int  peek(const Stack* s, KRSChange* out);
int  isStackEmpty(const Stack* s);
int  stackSize(const Stack* s);
void displayStack(const Stack* s);
void freeStack(Stack* s);

/* ── File I/O ─────────────────────────────────────────────── */
int saveStackToFile(const Stack* s, const char* filename);
int loadStackFromFile(Stack* s, const char* filename);

#endif /* STACK_H */
