#include "basis.h"
#include "common.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int make_not(char basis, const char *x, char *out) {
    /* Перевод not (~) из булева базиса в другие,
        возвращает 1, если поместилось и 0, если нет*/
    int len;
    if (basis == 'b') {
        len = snprintf(out, BUF, "~%s", x);
    } else if (basis == 'p') {
        len = snprintf(out, BUF, "(%s!%s)", x, x);
    } else {
        len = snprintf(out, BUF, "(%s|%s)", x, x);
    }
    return len < BUF;
}

static int make_and(char basis, const char *x, const char *y, char *out) {
    /* Перевод and (*) из булева базиса в другие,
        возвращает 1, если поместилось и 0, если нет*/
    int len;
    if (basis == 'b') {
        len = snprintf(out, BUF, "(%s*%s)", x, y);
    } else if (basis == 'p') {
        len = snprintf(out, BUF, "((%s!%s)!(%s!%s))", x, x, y, y);
    } else {
        len = snprintf(out, BUF, "((%s|%s)|(%s|%s))", x, y, x, y);
    }
    return len < BUF;
}

static int make_or(char basis, const char *x, const char *y, char *out) {
    /* Перевод or (+) из булева базиса в другие,
        возвращает 1, если поместилось и 0, если нет*/
    int len;
    if (basis == 'b') {
        len = snprintf(out, BUF, "(%s+%s)", x, y);
    } else if (basis == 'p') {
        len = snprintf(out, BUF, "((%s!%s)!(%s!%s))", x, y, x, y);
    } else {
        len = snprintf(out, BUF, "((%s|%s)|(%s|%s))", x, x, y, y);
    }
    return len < BUF;
}

static void free_buffers(char *result, char *term, char *tmp) {
    /* Освобождение рабочих строк в print_basis */
    free(result);
    free(term);
    free(tmp);
}

static int build_term(char basis, const char *names, int n, int mask,
                      char *term, char *tmp) {
    /* Функция для сборки терма в print_basis */
    char lit[8];
    int first_lit = 1;
    for (int i = 0; i < n; i++) {
        lit[0] = names[i];
        lit[1] = '\0';
        if (((mask >> (n - i - 1)) & 1) == 0) {
            if (!make_not(basis, lit, tmp)) {
                return 0;
            }
            strcpy(lit, tmp);
        }
        if (first_lit) {
            strcpy(term, lit);
            first_lit = 0;
        } else {
            if (!make_and(basis, term, lit, tmp)) {
                return 0;
            }
            strcpy(term, tmp);
        }
    }
    return 1;
}

static int build_function(char basis, const char *names, const unsigned char *f,
                          int n, char *result, char *term, char *tmp) {
    /* Сборка всей функции из термов в print_basis; 0 если не уместилась */
    int first_term = 1;
    for (int mask = 0; mask < (1 << n); mask++) {
        if (f[mask] == 1) {
            if (!build_term(basis, names, n, mask, term, tmp)) {
                return 0;
            }
            // Присоединение терма к результату
            if (first_term) {
                strcpy(result, term);
                first_term = 0;
            } else {
                if (!make_or(basis, result, term, tmp)) {
                    return 0;
                }
                strcpy(result, tmp);
            }
        }
    }
    return 1;
}

static void build_constant(char basis, const char *names, int value,
                           char *result, char *tmp) {
    /* 0: a*~a, при этом 1: a+~a */
    char pos[2] = {names[0], '\0'};
    make_not(basis, pos, tmp);
    if (value == 0) {
        make_and(basis, pos, tmp, result);
    } else {
        make_or(basis, pos, tmp, result);
    }
}

static void make_coefficients(unsigned char *k, int n) {
    /* Функция для преобразования f в вектор коэффицентов при всех возможных
     * комбинациях переменных, что позволяет построить полином */
    for (int i = 0; i < n; i++) {
        int bit = 1 << (n - 1 - i);
        for (int mask = 0; mask < (1 << n); mask++) {
            if (mask & bit) {
                k[mask] ^= k[mask ^ bit];
            }
        }
    }
}

static void print_basis(const char basis, const char *names,
                        const unsigned char *f, int n) {
    /* b — булев базис, p — базис на стрелке пирса, s — штрих шеффера */
    // Если нет переменных
    if (n == 0) {
        printf("%d\n", f[0]);
        return;
    }

    // Выделение памяти и проверка, что она выделилась
    char *result = malloc(BUF);
    char *term = malloc(BUF);
    char *tmp = malloc(BUF);
    if (result == NULL || term == NULL || tmp == NULL) {
        fprintf(stderr,
                "Не была выделена память, требуемая для перевода в базис.\n");
        free_buffers(result, term, tmp);
        return;
    }

    // Подсчёт единиц, чтобы отделить константы
    int ones = 0;
    for (int mask = 0; mask < (1 << n); mask++) {
        ones += f[mask];
    }

    if (ones == 0) {
        build_constant(basis, names, 0, result, tmp);
    } else if (ones == (1 << n)) {
        build_constant(basis, names, 1, result, tmp);
    } else if (!build_function(basis, names, f, n, result, term, tmp)) {
        printf("слишком длинная запись\n");
        free_buffers(result, term, tmp);
        return;
    }
    printf("%s\n", result);
    free_buffers(result, term, tmp);
}

void print_basis_boolean(const char *names, const unsigned char *f, int n) {
    printf("Базис {*, +, ~}: ");
    print_basis('b', names, f, n);
}

void print_basis_pierce(const char *names, const unsigned char *f, int n) {
    printf("Базис {!}: ");
    print_basis('p', names, f, n);
}

void print_basis_sheffer(const char *names, const unsigned char *f, int n) {
    printf("Базис {|}: ");
    print_basis('s', names, f, n);
}

void print_basis_zhegalkin(const char *names, const unsigned char *f, int n) {
    printf("Базис {^, *, 1}: ");

    // Копия f, выделение памяти и проверка того, что она выделилась
    unsigned char *k = malloc(1 << n);
    if (k == NULL) {
        fprintf(stderr,
                "Не была выделена память, требуемая для перевода в базис.\n");
        return;
    }
    memcpy(k, f, 1 << n);
    make_coefficients(k, n);

    // Печать слагаемых полинома
    int first_term = 1;
    for (int mask = 0; mask < (1 << n); mask++) {
        if (k[mask] == 1) {
            if (!first_term) {
                printf(" ^ ");
            }
            first_term = 0;
            if (mask == 0) {
                printf("1");
            } else {
                int first_lit = 1;
                // Сборка одночлена
                for (int i = 0; i < n; i++) {
                    if (((mask >> (n - 1 - i)) & 1) == 1) {
                        if (!first_lit) {
                            printf("*");
                        }
                        printf("%c", names[i]);
                        first_lit = 0;
                    }
                }
            }
        }
    }
    if (first_term) {
        printf("0");
    }
    printf("\n");
    free(k);
}
