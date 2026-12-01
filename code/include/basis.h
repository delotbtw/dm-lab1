#ifndef BASIS_H
#define BASIS_H

void print_basis_boolean(const char *names, const unsigned char *f, int n);

void print_basis_pierce(const char *names, const unsigned char *f, int n);

void print_basis_sheffer(const char *names, const unsigned char *f, int n);

void print_basis_zhegalkin(const char *names, const unsigned char *f, int n);

#endif
