# Домашнее задание к работе 16
## 1. Условие задачи
Для реализации заданий используйте функции, разработанные в заданиях 1–2.
Сгенерировать три массива со случайными вещественными числами
a₀, a₁, a₂, ..., aₙ, b₀, b₁, b₂, ..., bₘ, c₀, c₁, c₂, ..., cₗ,
количество элементов случайно в интервале от 10 до 50. Реализовать функцию,
которая возвращает новый массив (см. инд. вариант). Все 4 массива вывести на экран.
Вариант 2. Новый массив d₀, d₁, d₂, ..., dₙ, в котором чередуются числа всех трёх
последовательностей, то есть:
d₀ = a₀, d₁ = b₀, d₂ = c₀, d₃ = c₁, d₄ = b₁, d₅ = a₁, d₆ = a₂, ...
(нумерация элементов — с нуля).
## 2. Алгоритм
Случайно определить размеры массивов n, m, l в диапазоне 10–50 (функция random_size).
Выделить динамическую память под массивы a, b, c; проверить результат malloc.
Заполнить массивы a, b, c случайными вещественными числами из диапазона [-1; 1] (функция full_elements).
Вызвать функцию merge_elements(a, n, b, m, c, l, &size_d), которая:
вычисляет total = n + m + l и выделяет память под массив d;
перебирает индекс i, пока k < total;
для каждого i перебирает j = 0..2; при чётном i массивы берутся в порядке a, b, c, при нечётном — в обратном порядке c, b, a (q = (i % 2 == 0) ? j : 2 - j);
если i меньше размера выбранного массива, записывает arrays[q][i] в d[k] и увеличивает k;
после перебора всех трёх массивов увеличивает i;
записывает итоговый размер в *size_d и возвращает d.
Вывести массивы a, b, c, d функцией put_elements (по 9 чисел в строке).
Освободить память (free).
Порядок элементов в d получается «змейкой»:
a₀, b₀, c₀, c₁, b₁, a₁, a₂, b₂, c₂, c₃, b₃, a₃, ...
Если массивы имеют разную длину, элементы закончившегося массива пропускаются,
а оставшиеся массивы продолжают чередоваться. В d попадают все элементы a, b и c.
## 3. Блок-схема и код
![Блок-схема](https://github.com/Lerik612/domashka16/blob/master/block-schema.png)
```c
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
    setlocale(LC_ALL, "Russian");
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
```
## 4. Пример работы программы
Конкретные значения и размеры массивов зависят от генератора случайных чисел.
Массив a (18 элементов):
  -0,237   0,585  -0,677   0,295   0,419   0,126   0,176  -0,695   0,727
  -0,914  -0,042  -0,984  -0,739  -0,060  -0,341   0,235  -0,698   0,742

Массив b (14 элементов):
   0,421   0,624  -0,420  -0,845   0,694  -0,489  -0,908   0,245   0,113
   0,485   0,567   0,332  -0,808   0,590

Массив c (13 элементов):
   0,140   0,226   0,867  -0,076  -0,210   0,150   0,971   0,468   0,120
  -0,329  -0,298  -0,054   0,016

Массив d (45 элементов):
  -0,237   0,421   0,140   0,226   0,624   0,585  -0,677  -0,420   0,867
  -0,076  -0,845   0,295   0,419   0,694  -0,210   0,150  -0,489   0,126
   0,176  -0,908   0,971   0,468   0,245  -0,695   0,727   0,113   0,120
  -0,329   0,485  -0,914  -0,042   0,567  -0,298  -0,054   0,332  -0,984
  -0,739  -0,808   0,016   0,590  -0,060  -0,341   0,235  -0,698   0,742

## 5. Информация о разработчике
Баженова Валерия Андреевна 6ТИИ-261 1 ПОДГРУППА
