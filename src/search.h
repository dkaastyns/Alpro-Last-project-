#ifndef SEARCH_H
#define SEARCH_H


#include "student.h"

void mergeSort(Student arr[], int left, int right);
void merge(Student arr[], int left, int mid, int right);
int  binarySearch(Student arr[], int count, const char* nim);

#endif /* SEARCH_H */
