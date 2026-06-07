
#include "stack.h"
#include "ui.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

/* ── Initialization ───────────────────────────────────────── */

void initStack(Stack* s) {
    s->top   = NULL;
    s->count = 0;
}

/* ── Push — O(1) ──────────────────────────────────────────── */

void push(Stack* s, KRSChange change) {
    StackNode* newNode = (StackNode*)malloc(sizeof(StackNode));
    if (newNode == NULL) {
        printError("Gagal alokasi memori untuk stack!");
        return;
    }

    /* Set timestamp otomatis */
    {
        time_t now = time(NULL);
        struct tm* t = localtime(&now);
        strftime(change.waktu, MAX_WAKTU, "%d-%m-%Y %H:%M:%S", t);
    }

    memcpy(&newNode->data, &change, sizeof(KRSChange));
    newNode->next = s->top;
    s->top = newNode;
    s->count++;
}

/* ── Pop — O(1) ───────────────────────────────────────────── */

int pop(Stack* s, KRSChange* out) {
    StackNode* temp;

    if (s->top == NULL) {
        return 0;  /* Stack kosong */
    }

    temp = s->top;

    if (out != NULL) {
        memcpy(out, &temp->data, sizeof(KRSChange));
    }

    s->top = s->top->next;
    free(temp);
    s->count--;
    return 1;
}

/* ── Peek — O(1) ─────────────────────────────────────────── */

int peek(const Stack* s, KRSChange* out) {
    if (s->top == NULL) {
        return 0;
    }

    if (out != NULL) {
        memcpy(out, &s->top->data, sizeof(KRSChange));
    }
    return 1;
}

/* ── Status ───────────────────────────────────────────────── */

int isStackEmpty(const Stack* s) {
    return s->top == NULL;
}

int stackSize(const Stack* s) {
    return s->count;
}

/* ── Display ──────────────────────────────────────────────── */

void displayStack(const Stack* s) {
    StackNode* current;
    int pos;

    if (s->top == NULL) {
        printf("\n");
        printWarning("Riwayat KRS kosong. Belum ada perubahan yang dicatat.");
        return;
    }

    printf("\n");
    printf("  " BRIGHT_CYAN BOLD "  %-4s %-15s %-20s %-18s %-4s %-7s %-19s" RESET "\n",
           "No", "NIM", "Mahasiswa", "Mata Kuliah", "SKS", "Aksi", "Waktu");
    printf("  " DIM "  ");
    {
        int j;
        for (j = 0; j < UI_WIDTH - 6; j++) putchar('-');
    }
    printf(RESET "\n");

    current = s->top;
    pos = 1;
    while (current != NULL) {
        const char* aksiColor;
        const char* rowColor;

        /* Warna berdasarkan aksi */
        if (strcmp(current->data.aksi, "TAMBAH") == 0) {
            aksiColor = GREEN;
        } else {
            aksiColor = RED;
        }

        if (pos == 1) {
            rowColor = BRIGHT_WHITE;  /* TOP of stack */
        } else if (pos % 2 == 0) {
            rowColor = DIM WHITE;
        } else {
            rowColor = WHITE;
        }

        printf("  %s  %-4d %-15s %-20.20s %-18.18s %-4d " RESET,
               rowColor, pos,
               current->data.nim,
               current->data.nama,
               current->data.mata_kuliah,
               current->data.sks);
        printf("%s%-7s " RESET, aksiColor, current->data.aksi);
        printf("%s%-19s" RESET "\n", DIM, current->data.waktu);

        current = current->next;
        pos++;
    }

    printf("\n");
    printf("  " DIM "  Total perubahan: %d" RESET "\n", s->count);
    printf("  " CYAN "  >> TOP (terbaru): %s - %s (%s)" RESET "\n",
           s->top->data.nama,
           s->top->data.mata_kuliah,
           s->top->data.aksi);
}

/* ── Cleanup ──────────────────────────────────────────────── */

void freeStack(Stack* s) {
    StackNode* current = s->top;
    StackNode* next;

    while (current != NULL) {
        next = current->next;
        free(current);
        current = next;
    }

    s->top   = NULL;
    s->count = 0;
}

/* ── File I/O ─────────────────────────────────────────────── */

int saveStackToFile(const Stack* s, const char* filename) {
    FILE* fp = fopen(filename, "w");
    StackNode* current;
    
    if (fp == NULL) return 0;
    
    current = s->top;
    while (current != NULL) {
        fprintf(fp, "%s;%s;%s;%s;%d;%s\n",
                current->data.waktu,
                current->data.nim,
                current->data.nama,
                current->data.mata_kuliah,
                current->data.sks,
                current->data.aksi);
        current = current->next;
    }
    
    fclose(fp);
    return 1;
}

int loadStackFromFile(Stack* s, const char* filename) {
    FILE* fp = fopen(filename, "r");
    char line[512];
    KRSChange temp[1000];
    int count = 0;
    int i;
    
    if (fp == NULL) return 0;
    
    freeStack(s);
    
    while (fgets(line, sizeof(line), fp) && count < 1000) {
        char* token;
        
        line[strcspn(line, "\n")] = '\0';
        line[strcspn(line, "\r")] = '\0';
        
        token = strtok(line, ";");
        if (!token) continue;
        strncpy(temp[count].waktu, token, MAX_WAKTU - 1); temp[count].waktu[MAX_WAKTU - 1] = '\0';
        
        token = strtok(NULL, ";");
        if (!token) continue;
        strncpy(temp[count].nim, token, MAX_NIM - 1); temp[count].nim[MAX_NIM - 1] = '\0';
        
        token = strtok(NULL, ";");
        if (!token) continue;
        strncpy(temp[count].nama, token, MAX_NAMA - 1); temp[count].nama[MAX_NAMA - 1] = '\0';
        
        token = strtok(NULL, ";");
        if (!token) continue;
        strncpy(temp[count].mata_kuliah, token, MAX_MATKUL - 1); temp[count].mata_kuliah[MAX_MATKUL - 1] = '\0';
        
        token = strtok(NULL, ";");
        if (!token) continue;
        temp[count].sks = atoi(token);
        
        token = strtok(NULL, ";");
        if (!token) continue;
        strncpy(temp[count].aksi, token, 15); temp[count].aksi[15] = '\0';
        
        count++;
    }
    fclose(fp);
    
    /* Push secara reverse agar urutan top kembali seperti semula */
    for (i = count - 1; i >= 0; i--) {
        StackNode* newNode = (StackNode*)malloc(sizeof(StackNode));
        if (newNode) {
            memcpy(&newNode->data, &temp[i], sizeof(KRSChange));
            newNode->next = s->top;
            s->top = newNode;
            s->count++;
        }
    }
    
    return 1;
}
