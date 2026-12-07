#include <stdlib.h>
#include "task17.h"

int main(void) {
    FILE *input = fopen("1.txt", "r");
    int window[N];
    size_t head;
    size_t length;
    int status;

    if (input == NULL) {
        fprintf(stderr, "Cannot open 1.txt\n");
        return EXIT_FAILURE;
    }
    status = task(input, window, &head, &length);
    fclose(input);

    if (status != 0) {
        fprintf(stderr, "%s\n", status == 2 ? "Empty file" : "Invalid input");
        return EXIT_FAILURE;
    }
    if (length == 0) {
        puts("No matching segment");
        return EXIT_SUCCESS;
    }

    printf("Found:");
    for (size_t i = 0; i < length; i++) {
        printf(" %d", window[(head + i) % N]);
    }
    printf("\nLength: %zu\n", length);
    return EXIT_SUCCESS;
}
