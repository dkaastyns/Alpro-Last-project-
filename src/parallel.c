#include "parallel.h"
#include "ui.h"
#include <stdio.h>
#include <stdlib.h>
#include <windows.h>

/* ── Thread Worker ────────────────────────────────────────── */
static DWORD WINAPI calculateGPAThread(LPVOID param) {
    ThreadData* data   = (ThreadData*)param;
    GPAResult*  result = data->result;
    int i;

    result->angkatan  = data->angkatan;
    result->count     = 0;
    result->total_ipk = 0.0f;
    result->min_ipk   = 4.0f;
    result->max_ipk   = 0.0f;

    for (i = 0; i < data->totalCount; i++) {
        if (data->students[i].angkatan == data->angkatan) {
            result->count++;
            result->total_ipk += data->students[i].ipk;
            
            if (data->students[i].ipk < result->min_ipk) {
                result->min_ipk = data->students[i].ipk;
            }
            if (data->students[i].ipk > result->max_ipk) {
                result->max_ipk = data->students[i].ipk;
            }
        }
    }

    if (result->count > 0) {
        result->avg_ipk = result->total_ipk / result->count;
    } else {
        result->avg_ipk = 0.0f;
        result->min_ipk = 0.0f;
    }

    return 0;
}

/* ── Helper: Find unique angkatan values ─────────────────── */
static int findUniqueAngkatan(Student* students, int count, 
                              int angkatanList[], int max_angkatan) {
    int i, j;
    int numAngkatan = 0;

    for (i = 0; i < count; i++) {
        int found = 0;
        for (j = 0; j < numAngkatan; j++) {
            if (angkatanList[j] == students[i].angkatan) {
                found = 1;
                break;
            }
        }
        if (!found && numAngkatan < max_angkatan) {
            angkatanList[numAngkatan++] = students[i].angkatan;
        }
    }

    /* Simple Bubble Sort to order angkatan ascending */
    for (i = 0; i < numAngkatan - 1; i++) {
        for (j = 0; j < numAngkatan - i - 1; j++) {
            if (angkatanList[j] > angkatanList[j+1]) {
                int temp = angkatanList[j];
                angkatanList[j] = angkatanList[j+1];
                angkatanList[j+1] = temp;
            }
        }
    }

    return numAngkatan;
}

/* ── Parallel Execution ───────────────────────────────────── */
void rekapIPKParallel(Student* students, int count,
                      GPAResult results[], int* numResults,
                      double* elapsedMs) {
    int angkatanList[MAX_ANGKATAN];
    int numAngkatan;
    HANDLE threads[MAX_ANGKATAN];
    ThreadData threadData[MAX_ANGKATAN];
    LARGE_INTEGER start, end, freq;
    int i;

    numAngkatan = findUniqueAngkatan(students, count, angkatanList, MAX_ANGKATAN);
    if (numAngkatan == 0) {
        *numResults = 0;
        if (elapsedMs) *elapsedMs = 0.0;
        return;
    }

    QueryPerformanceFrequency(&freq);
    QueryPerformanceCounter(&start);

    for (i = 0; i < numAngkatan; i++) {
        threadData[i].students   = students;
        threadData[i].totalCount = count;
        threadData[i].angkatan   = angkatanList[i];
        threadData[i].result     = &results[i];

        threads[i] = CreateThread(
            NULL, 0, calculateGPAThread, &threadData[i], 0, NULL
        );
    }

    WaitForMultipleObjects(numAngkatan, threads, TRUE, INFINITE);

    QueryPerformanceCounter(&end);

    if (elapsedMs != NULL) {
        *elapsedMs = ((double)(end.QuadPart - start.QuadPart) / freq.QuadPart) * 1000.0;
    }

    for (i = 0; i < numAngkatan; i++) {
        CloseHandle(threads[i]);
    }

    *numResults = numAngkatan;
}

/* ── Serial Execution (For Comparison) ────────────────────── */
void rekapIPKSerial(Student* students, int count,
                    GPAResult results[], int* numResults,
                    double* elapsedMs) {
    int angkatanList[MAX_ANGKATAN];
    int numAngkatan;
    ThreadData td;
    LARGE_INTEGER start, end, freq;
    int i;

    numAngkatan = findUniqueAngkatan(students, count, angkatanList, MAX_ANGKATAN);
    if (numAngkatan == 0) {
        *numResults = 0;
        if (elapsedMs) *elapsedMs = 0.0;
        return;
    }

    QueryPerformanceFrequency(&freq);
    QueryPerformanceCounter(&start);

    td.students   = students;
    td.totalCount = count;

    for (i = 0; i < numAngkatan; i++) {
        td.angkatan = angkatanList[i];
        td.result   = &results[i];
        calculateGPAThread(&td);
    }

    QueryPerformanceCounter(&end);

    if (elapsedMs != NULL) {
        *elapsedMs = ((double)(end.QuadPart - start.QuadPart) / freq.QuadPart) * 1000.0;
    }

    *numResults = numAngkatan;
}
