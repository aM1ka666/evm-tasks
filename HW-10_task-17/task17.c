#include "task17.h"

int task(FILE *input, int *window, size_t *head, size_t *length) {
    size_t count = 0;
    size_t latest_change = 0;
    size_t previous_change = 0;
    size_t third_change = 0;
    int previous_value = 0;
    int value;
    int read_status;

    *head = 0;
    *length = 0;
    while ((read_status = fscanf(input, "%d", &value)) == 1) {
        if (*length != 0) {
            /* Keep the answer while checking the rest of the input. */
            continue;
        }
        if (count != 0 && value != previous_value) {
            third_change = previous_change;
            previous_change = latest_change;
            latest_change = count;
        }
        window[count % N] = value;
        previous_value = value;
        count++;

        if (count >= N) {
            size_t first = count - N;

            if (matches_window(window, first, count - 1, latest_change,
                               previous_change, third_change)) {
                *head = first % N;
                *length = N;
            }
        }
    }

    if (read_status == 0 || !feof(input)) {
        return 1;
    }
    if (count == 0) {
        return 2;
    }
    if (count < N && matches_window(window, 0, count - 1, latest_change,
                                    previous_change, third_change)) {
        *length = count;
    }
    return 0;
}

int matches_window(const int *window, size_t first, size_t last,
                   size_t latest_change, size_t previous_change,
                   size_t third_change) {
    /* A change is stored as the position of the right-hand element. */
    if (first == last) {
        return 1;
    }
    if (latest_change <= first || third_change > first) {
        return 0;
    }
    if (previous_change <= first) {
        return latest_change == first + 1 || latest_change == last;
    }
    return latest_change - previous_change == 1 &&
           window[first % N] == window[last % N];
}
