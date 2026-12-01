#ifndef INPUT_H
#define INPUT_H

int read_formula(const char *path, char *buffer, int size);
int collect_vars(const char *formula, char *names);

#endif