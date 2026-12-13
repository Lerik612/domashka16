#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <locale.h>

#define MIN_SIZE 10
#define MAX_SIZE 50


double* full_elements(double* ptr_array, int size)
{
    for (int i = 0; i < size; i++)
        ptr_array[i] = (double)rand() / RAND_MAX * 2.0 - 1.0;
    return ptr_array;
}

// Печать элементов массива (задания 1-2). Возвращает число напечатанных 
int put_elements(double* ptr_array, int size)
{
    for (int i = 0; i < size; i++) {
        printf("%8.3f", ptr_array[i]);
        if ((i + 1) % 9 == 0 || i == size - 1)
            printf("\n");
    }
    return size;
}

double* merge_elements(const double* a, int n,
    const double* b, int m,
    const double* c, int l,
    int* size_d)
{
    const double* arrays[3] = { a, b, c };
    int sizes[3] = { n, m, l };
    int total = n + m + l;
    int k = 0;                       

    double* d = (double*)malloc(total * sizeof(double));
    if (d == NULL)
        return NULL;

    for (int i = 0; k < total; i++) {
        for (int j = 0; j < 3; j++) {
           
            int q = (i % 2 == 0) ? j : 2 - j;
            if (i < sizes[q])
                d[k++] = arrays[q][i];
        }
    }

    *size_d = total;
    return d;
}

int random_size(void)
{
    return MIN_SIZE + rand() % (MAX_SIZE - MIN_SIZE + 1);
}

int main(void)
{
    setlocale(LC_ALL, ".UTF-8");
    srand((unsigned)time(NULL));

    int n = random_size();
    int m = random_size();
    int l = random_size();
    int size_d = 0;

    double* a = (double*)malloc(n * sizeof(double));
    double* b = (double*)malloc(m * sizeof(double));
    double* c = (double*)malloc(l * sizeof(double));

    if (a == NULL || b == NULL || c == NULL) {
        puts("error");
        free(a);
        free(b);
        free(c);
        return -1;
    }

    full_elements(a, n);
    full_elements(b, m);
    full_elements(c, l);

    double* d = merge_elements(a, n, b, m, c, l, &size_d);
    if (d == NULL) {
        puts("error");
        free(a);
        free(b);
        free(c);
        return -1;
    }

    printf("Массив a (%d элементов):\n", n);
    put_elements(a, n);
    printf("\nМассив b (%d элементов):\n", m);
    put_elements(b, m);
    printf("\nМассив c (%d элементов):\n", l);
    put_elements(c, l);
    printf("\nМассив d (%d элементов):\n", size_d);
    put_elements(d, size_d);

    free(a);
    free(b);
    free(c);
    free(d);
    return 0;
}