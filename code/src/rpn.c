#include "rpn.h"
#include "common.h"
#include <ctype.h>

static int priority(char c) {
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

void to_rpn(const char *input, char *output) {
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
