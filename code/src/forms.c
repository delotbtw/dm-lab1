#include "forms.h"
#include <stdio.h>

void print_pdnf(const char *names, const unsigned char *f, int n) {
    /* Функция для вывода выражения в СДНФ */
    int first = 1;
    printf("СДНФ: ");

    for (int mask = 0; mask < (1 << n); mask++) {
        if (f[mask] == 1) {
            if (first == 0) {
                printf("+");
            }
            printf("(");
            for (int i = 0; i < n; i++) {
                int bit = (mask >> (n - 1 - i)) & 1;
                if (i > 0) {
                    printf("*");
                }
                if (bit == 0) {
                    printf("~");
                }
                printf("%c", names[i]);
            }
            // Нет переменных: единственный терм это константа 1
            if (n == 0) {
                printf("1");
            }
            printf(")");
            first = 0;
        }
    }
    if (first) {
        printf("не существует, т.к. функция тождественно равна 0.");
    }
    printf("\n");
}

void print_pcnf(const char *names, const unsigned char *f, int n) {
    /* Функция для вывода выражения в СКНФ */
    int first = 1;
    printf("СКНФ: ");

    for (int mask = 0; mask < (1 << n); mask++) {
        if (f[mask] == 0) {
            if (first == 0) {
                printf("*");
            }
            printf("(");
            for (int i = 0; i < n; i++) {
                int bit = (mask >> (n - 1 - i)) & 1;
                if (i > 0) {
                    printf("+");
                }
                if (bit == 1) {
                    printf("~");
                }
                printf("%c", names[i]);
            }
            // Нет переменных: единственный множитель это константа 0
            if (n == 0) {
                printf("0");
            }
            printf(")");
            first = 0;
        }
    }
    if (first) {
        printf("не существует, т.к. функция тождественно равна 1.");
    }
    printf("\n");
}