#include "dummy.h"
#include <stdio.h>

void print_dummy(const char *names, const unsigned char *f, int n) {
    /* Функция для выявления фиктивных переменных */

    printf("Фиктивные переменные: ");
    int found = 0;
    for (int i = 0; i < n; i++) {
        int bit = 1 << (n - 1 - i);
        int is_dummy = 1;

        for (int mask = 0; mask < (1 << n); mask++) {
            int pair_mask = mask ^ bit;
            if (f[mask] != f[pair_mask]) {
                is_dummy = 0;
                break;
            }
        }

        if (is_dummy) {
            if (found) {
                printf(", ");
            }
            printf("%c", names[i]);
            found = 1;
        }
    }
    if (!found) {
        printf("нет");
    }
    printf("\n");
}
