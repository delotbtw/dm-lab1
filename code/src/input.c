#include "input.h"
#include "common.h"
#include <ctype.h>
#include <stdio.h>
#include <string.h>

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

        int len = 0;
        for (int i = 0; buffer[i] != '\0'; i++) {
            if (!isspace((unsigned char)buffer[i])) {
                buffer[len++] = tolower((unsigned char)buffer[i]);
            }
        }
        buffer[len] = '\0';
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
