#include "table.h"
#include "common.h"
#include <ctype.h>
#include <stdio.h>

static int calculate(const char *rpn, const char *names, int n, int mask) {
    /* Функция для вычисления значения выражения в конкретной строке */
    char stack[MAX_LENGTH];
    int top = -1;

    for (int i = 0; rpn[i] != '\0'; i++) {
        char c = rpn[i];
        if (c == '0' || c == '1') {
            stack[++top] = c - '0';
        } else if (isalpha((unsigned char)c)) {
            for (int k = 0; k < n; k++) {
                if (names[k] == c) {
                    stack[++top] = (mask >> (n - 1 - k)) & 1;
                }
            }
        } else if (c == '~') {
            stack[top] = !stack[top];
        } else {
            int b = stack[top--];
            int a = stack[top--];
            int r = 0;
            if (c == '*')
                r = a && b;
            if (c == '|')
                r = !(a && b);
            if (c == '+')
                r = a || b;
            if (c == '!')
                r = !(a || b);
            if (c == '^')
                r = a != b;
            if (c == '>')
                r = !a || b;
            if (c == '<')
                r = a && !b;
            if (c == '=')
                r = a == b;
            stack[++top] = r;
        }
    }
    return stack[top];
}

void fill_table(const char *rpn, const char *names, int n, unsigned char *f) {
    /* Функция для заполнения вектора значений */
    for (int mask = 0; mask < (1 << n); mask++) {
        f[mask] = calculate(rpn, names, n, mask);
    }
}

void print_table(const char *names, const unsigned char *f, int n) {
    /* Печать таблицы истинности из готового вектора значений */
    for (int i = 0; i < n; i++) {
        printf(" %c |", names[i]);
    }
    printf(" F\n");

    for (int mask = 0; mask < (1 << n); mask++) {
        for (int i = 0; i < n; i++) {
            printf(" %d |", (mask >> (n - 1 - i)) & 1);
        }
        printf(" %d\n", f[mask]);
    }
}
