#include "basis.h"
#include "common.h"
#include "dummy.h"
#include "forms.h"
#include "input.h"
#include "rpn.h"
#include "table.h"
#include <stdio.h>
#include <stdlib.h>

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
    print_pcnf(names, f, n);
    printf("=========\n");

    // Печать фиктивных переменных
    print_dummy(names, f, n);
    printf("=========\n");

    // Печать функции в базисах
    print_basis_boolean(names, f, n);
    print_basis_pierce(names, f, n);
    print_basis_sheffer(names, f, n);
    print_basis_zhegalkin(names, f, n);
    printf("=========\n");

    // Освобождение памяти вектора значений
    free(f);

    return 0;
}
