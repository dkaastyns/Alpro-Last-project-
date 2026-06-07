
#include "search.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* ── Merge — helper untuk Merge Sort ─────────────────────── */

void merge(Student arr[], int left, int mid, int right) {
    int n1 = mid - left + 1;
    int n2 = right - mid;
    int i, j, k;

    /* Alokasi array sementara */
    Student* L = (Student*)malloc(n1 * sizeof(Student));
    Student* R = (Student*)malloc(n2 * sizeof(Student));

    if (L == NULL || R == NULL) {
        if (L) free(L);
        if (R) free(R);
        return;
    }

    /* Copy data ke array sementara */
    for (i = 0; i < n1; i++) {
        memcpy(&L[i], &arr[left + i], sizeof(Student));
    }
    for (j = 0; j < n2; j++) {
        memcpy(&R[j], &arr[mid + 1 + j], sizeof(Student));
    }

    /* Merge kembali ke array utama */
    i = 0;
    j = 0;
    k = left;

    while (i < n1 && j < n2) {
        if (strcmp(L[i].nim, R[j].nim) <= 0) {
            memcpy(&arr[k], &L[i], sizeof(Student));
            i++;
        } else {
            memcpy(&arr[k], &R[j], sizeof(Student));
            j++;
        }
        k++;
    }

    /* Copy sisa elemen */
    while (i < n1) {
        memcpy(&arr[k], &L[i], sizeof(Student));
        i++;
        k++;
    }
    while (j < n2) {
        memcpy(&arr[k], &R[j], sizeof(Student));
        j++;
        k++;
    }

    free(L);
    free(R);
}

/* ── Merge Sort — O(n log n) ─────────────────────────────── */
void mergeSort(Student arr[], int left, int right) {
    if (left < right) {
        int mid = left + (right - left) / 2;

        /* DIVIDE & CONQUER */
        mergeSort(arr, left, mid);
        mergeSort(arr, mid + 1, right);

        /* COMBINE */
        merge(arr, left, mid, right);
    }
}

/* ── Binary Search — O(log n) ────────────────────────────── */
int binarySearch(Student arr[], int count, const char* nim) {
    int left  = 0;
    int right = count - 1;

    while (left <= right) {
        int mid = left + (right - left) / 2;
        int cmp = strcmp(arr[mid].nim, nim);

        if (cmp == 0) {
            return mid;     /* Ditemukan! */
        } else if (cmp < 0) {
            left = mid + 1;  /* Cari di kanan */
        } else {
            right = mid - 1; /* Cari di kiri */
        }
    }

    return -1;  /* Tidak ditemukan */
}
