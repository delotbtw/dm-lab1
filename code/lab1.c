#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LENGTH 256
#define MAXVARS 20

int priority(char c) {
    // отрицание
    if (c == '~')
        return 8;
    // конъюнкция
    if (c == '*')
        return 7;
    // штрих шеффера
    if (c == '|')
        return 6;
    // дизъюнкция
    if (c == '+')
        return 5;
    // стрелка пирса
    if (c == '!')
        return 4;
    // xor
    if (c == '^')
        return 3;
    // импликация и коимпликация
    if (c == '>' || c == '<')
        return 2;
    // эквиваленция
    if (c == '=')
        return 1;
    return 0;
}

int read_formula(const char *path, char *buffer, int size) {
    /* Функция для чтения формулы из файла */

    FILE *file = fopen(path, "r");
    if (file == NULL) {
        perror("Ошибка открытия файла");
        return 1;
    }

    // Чтение и приведение к нижнему регистру
    if (fgets(buffer, size, file) != NULL) {
        buffer[strcspn(buffer, "\n")] = '\0';

        for (int i = 0; buffer[i] != '\0'; i++) {
            buffer[i] = tolower((unsigned char)buffer[i]);
        }
    } else {
        fprintf(stderr, "Файл пуст!\n");
        fclose(file);
        return 1;
    }
    fclose(file);
    return 0;
}

int collect_vars(const char *formula, char *names) {
    /* Функция для сбора переменных */
    int used[26] = {0};

    // Флажки
    for (int i = 0; formula[i] != '\0'; i++) {
        if (isalpha((unsigned char)formula[i])) {
            used[formula[i] - 'a'] = 1;
        }
    }

    // Подготовка к выдаче ответа
    int n = 0;
    for (int k = 0; k < 26; k++) {
        if (used[k]) {
            if (n == MAXVARS) {
                return -1;
            }
            names[n] = 'a' + k;
            n++;
        }
    }
    names[n] = '\0';
    return n;
}

void to_rpn(char *input, char *output) {
    /* Перевод формулы в постфиксную форму записи */
    char stack[MAX_LENGTH];
    int top = -1;
    int out = 0;

    for (int i = 0; input[i] != '\0'; i++) {
        char c = input[i];
        if (isalnum(c)) {
            output[out++] = c;
        } else if (c == '(') {
            stack[++top] = c;
        } else if (c == ')') {
            while (top != -1 && stack[top] != '(') {
                output[out++] = stack[top--];
            }
            top--;
        } else if (c == '~') {
            stack[++top] = c;
        } else {
            while (top != -1 && priority(stack[top]) >= priority(c)) {
                output[out++] = stack[top--];
            }
            stack[++top] = c;
        }
    }
    while (top != -1) {
        output[out++] = stack[top--];
    }
    output[out] = '\0';
}

int calculate(const char *rpn, const char *names, int n, int mask) {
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

void print_pdnf(const char *names, const unsigned char *f, int n) {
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
            printf(")");
            first = 0;
        }
    }
    if (first) {
        printf("не существует, т.к. функция тождественно равна 1.");
    }
    printf("\n");
}

int main(int argc, char *argv[]) {
    // Проверка того, что файл вообще передали
    if (argc < 2) {
        fprintf(stderr, "Нужен путь к файлу\n");
        return 1;
    }
    printf("=========\n");
    printf("Файл %s\n", argv[1]);
    printf("=========\n");

    // Чтение файла
    char buffer[MAX_LENGTH];
    if (read_formula(argv[1], buffer, MAX_LENGTH) != 0) {
        return 1;
    }
    printf("Формула: %s\n", buffer);
    printf("=========\n");

    // Сбор переменных
    char names[MAXVARS + 1];
    int n = collect_vars(buffer, names);
    if (n < 0) {
        fprintf(stderr, "Слишком много переменных (максимум %d)\n", MAXVARS);
        return 1;
    }

    // Выделение памяти под вектор значений выражения
    unsigned char *f = malloc(1 << n);
    if (f == NULL) {
        fprintf(stderr, "Не хватило памяти\n");
        return 1;
    }

    // Формула после приведения к постфиксной форме записи
    char rpn[MAX_LENGTH];
    to_rpn(buffer, rpn);

    // Поиск вектора значений и печать таблицы
    fill_table(rpn, names, n, f);
    print_table(names, f, n);
    printf("=========\n");

    // Печать СДНФ и СКНФ
    print_pdnf(names, f, n);
    printf("=========\n");
    print_pcnf(names, f, n);

    // Освобождение памяти вектора значений
    free(f);

    return 0;
}
