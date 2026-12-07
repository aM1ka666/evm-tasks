#ifndef HW_10_TASK_17_H
#define HW_10_TASK_17_H

#include <stdio.h>

#define N 5

int main(void);

/* head and length describe the answer in window. A zero length means no match.
   Return 0 on success, 1 for invalid input, 2 for an empty file. */
int task(FILE *input, int *window, size_t *head, size_t *length);
int matches_window(const int *window, size_t first, size_t last,
                   size_t latest_change, size_t previous_change,
                   size_t third_change);

#endif
