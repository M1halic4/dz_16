#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <locale.h>

double* full_elements(double* ptr_array, int size);
int put_elements(double* ptr_array, int size);
double* calc_d(double* a, int na, double* b, int nb, double* c, int nc, int* nd);
int dz();

int main() {

    setlocale(LC_ALL, "RUS");
    
    srand((unsigned int)time(NULL));
    dz();
    
    return 0;
}

double* full_elements(double* ptr_array, int size) {
    for (int i = 0; i < size; i++) {
        ptr_array[i] = -1.0 + 2.0 * rand() / RAND_MAX;
    }
    return ptr_array;
}

int put_elements(double* ptr_array, int size) {
    for (int i = 0; i < size; i++) {
        printf("%.2lf ", ptr_array[i]);
    }
    printf("\n");
    return 0;
}

double* calc_d(double* a, int na, double* b, int nb, double* c, int nc, int* nd) {
    int min_size = na;
    if (nb < min_size) min_size = nb;
    if (nc < min_size) min_size = nc;

    *nd = min_size;
    double* d = (double*)malloc(min_size * sizeof(double));
    if (d == NULL) return NULL;

    for (int i = 0; i < min_size; i++) {
        double m = a[i];
        if (b[i] < m) m = b[i];
        if (c[i] < m) m = c[i];
        d[i] = m;
    }
    return d;
}

int dz() {
    int na = 10 + rand() % 41;
    int nb = 10 + rand() % 41;
    int nc = 10 + rand() % 41;

    double* a = (double*)malloc(na * sizeof(double));
    double* b = (double*)malloc(nb * sizeof(double));
    double* c = (double*)malloc(nc * sizeof(double));

    if (a == NULL || b == NULL || c == NULL) {
        puts("error");
        return -1;
    }

    full_elements(a, na);
    full_elements(b, nb);
    full_elements(c, nc);

    printf("Массив A (%d элементов):\n", na);
    put_elements(a, na);

    printf("\nМассив B (%d элементов):\n", nb);
    put_elements(b, nb);

    printf("\nМассив C (%d элементов):\n", nc);
    put_elements(c, nc);

    int nd = 0;
    double* d = calc_d(a, na, b, nb, c, nc, &nd);

    if (d != NULL) {
        printf("\nМассив D (%d элементов):\n", nd);
        put_elements(d, nd);
        free(d);
    }

    free(a);
    free(b);
    free(c);

    return 0;
}
