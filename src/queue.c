
#include "queue.h"
#include "ui.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* ── Initialization ───────────────────────────────────────── */

void initQueue(Queue* q) {
    q->front      = NULL;
    q->rear       = NULL;
    q->count      = 0;
    q->nextNumber = 1;
}

/* ── Enqueue — O(1) ──────────────────────────────────────── */

int enqueue(Queue* q, const char* nim, const char* nama, const char* jenis) {
    QueueNode* newNode = (QueueNode*)malloc(sizeof(QueueNode));
    if (newNode == NULL) {
        return -1;  /* Gagal alokasi memori */
    }

    strncpy(newNode->data.nim,           nim,   MAX_NIM - 1);
    strncpy(newNode->data.nama,          nama,  MAX_NAMA - 1);
    strncpy(newNode->data.jenis_layanan, jenis, MAX_LAYANAN - 1);
    newNode->data.nim[MAX_NIM - 1]              = '\0';
    newNode->data.nama[MAX_NAMA - 1]            = '\0';
    newNode->data.jenis_layanan[MAX_LAYANAN - 1]= '\0';
    newNode->data.nomor_antrian = q->nextNumber;
    newNode->next = NULL;

    if (q->rear == NULL) {
        /* Queue kosong */
        q->front = newNode;
        q->rear  = newNode;
    } else {
        q->rear->next = newNode;
        q->rear       = newNode;
    }

    q->count++;
    return q->nextNumber++;  /* Return nomor antrian */
}

/* ── Dequeue — O(1) ──────────────────────────────────────── */

int dequeue(Queue* q, QueueData* out) {
    QueueNode* temp;

    if (q->front == NULL) {
        return 0;  /* Queue kosong */
    }

    temp = q->front;

    /* Copy data ke output */
    if (out != NULL) {
        memcpy(out, &temp->data, sizeof(QueueData));
    }

    q->front = q->front->next;
    if (q->front == NULL) {
        q->rear = NULL;  /* Queue menjadi kosong */
    }

    free(temp);
    q->count--;
    return 1;  /* Berhasil */
}

/* ── Peek — O(1) ─────────────────────────────────────────── */

int peekQueue(const Queue* q, QueueData* out) {
    if (q->front == NULL) {
        return 0;
    }

    if (out != NULL) {
        memcpy(out, &q->front->data, sizeof(QueueData));
    }
    return 1;
}

/* ── Status ───────────────────────────────────────────────── */

int isQueueEmpty(const Queue* q) {
    return q->front == NULL;
}

int queueSize(const Queue* q) {
    return q->count;
}

/* ── Display ──────────────────────────────────────────────── */

void displayQueue(const Queue* q) {
    QueueNode* current;
    int pos;

    if (q->front == NULL) {
        printf("\n");
        printWarning("Antrian kosong. Tidak ada mahasiswa yang menunggu.");
        return;
    }

    printf("\n");
    printf("  " BRIGHT_CYAN BOLD "  %-5s %-15s %-30s %-25s" RESET "\n",
           "No", "NIM", "Nama", "Jenis Layanan");
    printf("  " DIM "  ");
    {
        int j;
        for (j = 0; j < UI_WIDTH - 6; j++) putchar('-');
    }
    printf(RESET "\n");

    current = q->front;
    pos = 1;
    while (current != NULL) {
        const char* color;
        if (pos == 1) {
            color = BRIGHT_GREEN;  /* Highlight yang paling depan */
        } else if (pos % 2 == 0) {
            color = DIM WHITE;
        } else {
            color = WHITE;
        }

        printf("  %s  %-5d %-15s %-30.30s %-25.25s" RESET "\n",
               color,
               current->data.nomor_antrian,
               current->data.nim,
               current->data.nama,
               current->data.jenis_layanan);

        current = current->next;
        pos++;
    }

    printf("\n");
    printf("  " DIM "  Total dalam antrian: %d" RESET "\n", q->count);

    if (q->front != NULL) {
        printf("  " GREEN "  >> Berikutnya: %s (%s)" RESET "\n",
               q->front->data.nama,
               q->front->data.jenis_layanan);
    }
}

/* ── Cleanup ──────────────────────────────────────────────── */

void freeQueue(Queue* q) {
    QueueNode* current = q->front;
    QueueNode* next;

    while (current != NULL) {
        next = current->next;
        free(current);
        current = next;
    }

    q->front      = NULL;
    q->rear       = NULL;
    q->count      = 0;
    q->nextNumber = 1;
}

/* ── File I/O ─────────────────────────────────────────────── */

int saveQueueToFile(const Queue* q, const char* filename) {
    FILE* fp = fopen(filename, "w");
    QueueNode* current;
    
    if (fp == NULL) return 0;
    
    current = q->front;
    while (current != NULL) {
        fprintf(fp, "%d;%s;%s;%s\n",
                current->data.nomor_antrian,
                current->data.nim,
                current->data.nama,
                current->data.jenis_layanan);
        current = current->next;
    }
    
    fclose(fp);
    return 1;
}

int loadQueueFromFile(Queue* q, const char* filename) {
    FILE* fp = fopen(filename, "r");
    char line[256];
    int maxNumber = 0;
    
    if (fp == NULL) return 0;
    
    freeQueue(q);
    
    while (fgets(line, sizeof(line), fp)) {
        char nim[MAX_NIM], nama[MAX_NAMA], jenis[MAX_LAYANAN];
        int no;
        char* token;
        
        line[strcspn(line, "\n")] = '\0';
        line[strcspn(line, "\r")] = '\0';
        
        token = strtok(line, ";");
        if (!token) continue;
        no = atoi(token);
        
        token = strtok(NULL, ";");
        if (!token) continue;
        strncpy(nim, token, MAX_NIM - 1); nim[MAX_NIM - 1] = '\0';
        
        token = strtok(NULL, ";");
        if (!token) continue;
        strncpy(nama, token, MAX_NAMA - 1); nama[MAX_NAMA - 1] = '\0';
        
        token = strtok(NULL, ";");
        if (!token) continue;
        strncpy(jenis, token, MAX_LAYANAN - 1); jenis[MAX_LAYANAN - 1] = '\0';
        
        {
            QueueNode* newNode = (QueueNode*)malloc(sizeof(QueueNode));
            if (newNode) {
                newNode->data.nomor_antrian = no;
                strcpy(newNode->data.nim, nim);
                strcpy(newNode->data.nama, nama);
                strcpy(newNode->data.jenis_layanan, jenis);
                newNode->next = NULL;
                
                if (q->rear == NULL) {
                    q->front = newNode;
                    q->rear = newNode;
                } else {
                    q->rear->next = newNode;
                    q->rear = newNode;
                }
                q->count++;
                
                if (no > maxNumber) {
                    maxNumber = no;
                }
            }
        }
    }
    
    q->nextNumber = maxNumber + 1;
    fclose(fp);
    return 1;
}
