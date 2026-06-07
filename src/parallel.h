#ifndef PARALLEL_H
#define PARALLEL_H


#include "student.h"

#define MAX_ANGKATAN 10

typedef struct {
    int   angkatan;
    int   count;
    float min_ipk;
    float max_ipk;
    float avg_ipk;
    float total_ipk;
} GPAResult;

typedef struct {
    Student*   students;
    int        totalCount;
    int        angkatan;
    GPAResult* result;
} ThreadData;

/* ── Functions ────────────────────────────────────────────── */
void rekapIPKParallel(Student* students, int count,
                      GPAResult results[], int* numResults,
                      double* elapsedMs);
void rekapIPKSerial(Student* students, int count,
                    GPAResult results[], int* numResults,
                    double* elapsedMs);

#endif /* PARALLEL_H */
