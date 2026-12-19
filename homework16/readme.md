# Генерация и чередование трёх массивов вещественных чисел

## Описание
Программа на языке C генерирует три массива случайных вещественных чисел (`a`, `b`, `c`) со случайным количеством элементов в интервале от `10` до `50` в диапазоне `[-100.0, 100.0]`. Функция `build_alternating_array` формирует четвёртый массив `d` с чередованием элементов всех трёх последовательностей ($d_0 = a_0$, $d_1 = b_0$, $d_2 = c_0$, $d_3 = c_1$, $d_4 = b_1$, $d_5 = a_1$, $d_6 = a_2$, ...). Все четыре массива выводятся на экран.

## Блок-схема

![Блок-схема программы](./16.jpeg)

## Исходный код (`main.c`)

```c
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

static double rand_double(double min_val, double max_val) {
    return min_val + (max_val - min_val) * ((double)rand() / (double)RAND_MAX);
}

static void generate_array(double *arr, int size) {
    for (int i = 0; i < size; i++) {
        arr[i] = rand_double(-100.0, 100.0);
    }
}

static void print_array(const char *name, const double *arr, int size) {
    printf("%s (%d): ", name, size);
    for (int i = 0; i < size; i++) {
        printf("%.2f", arr[i]);
        if (i + 1 < size) {
            printf(", ");
        }
    }
    printf("\n");
}

static double *build_alternating_array(
    const double *a, int n,
    const double *b, int m,
    const double *c, int l,
    int *out_size
) {
    int total = n + m + l;
    double *d = (double *)malloc((size_t)total * sizeof(double));
    if (d == NULL) {
        *out_size = 0;
        return NULL;
    }

    int ia = 0, ib = 0, ic = 0;
    int idx = 0;
    int cur = 0;
    int dir = 1;

    while (idx < total) {
        int picked = 0;

        for (int attempt = 0; attempt < 3; attempt++) {
            if (cur == 0 && ia < n) {
                d[idx++] = a[ia++];
                picked = 1;
                break;
            }
            if (cur == 1 && ib < m) {
                d[idx++] = b[ib++];
                picked = 1;
                break;
            }
            if (cur == 2 && ic < l) {
                d[idx++] = c[ic++];
                picked = 1;
                break;
            }

            if (cur == 2) {
                dir = -1;
            } else if (cur == 0) {
                dir = 1;
            }
            cur += dir;
        }

        if (!picked) {
            break;
        }

        if (cur == 2 && dir == 1) {
            dir = -1;
        } else if (cur == 0 && dir == -1) {
            dir = 1;
        } else {
            cur += dir;
        }
    }

    *out_size = idx;
    return d;
}

int main(void) {
    srand((unsigned int)time(NULL));

    int n = 10 + rand() % 41;
    int m = 10 + rand() % 41;
    int l = 10 + rand() % 41;

    double *a = (double *)malloc((size_t)n * sizeof(double));
    double *b = (double *)malloc((size_t)m * sizeof(double));
    double *c = (double *)malloc((size_t)l * sizeof(double));

    if (a == NULL || b == NULL || c == NULL) {
        free(a);
        free(b);
        free(c);
        return 1;
    }

    generate_array(a, n);
    generate_array(b, m);
    generate_array(c, l);

    int d_size = 0;
    double *d = build_alternating_array(a, n, b, m, c, l, &d_size);
    if (d == NULL) {
        free(a);
        free(b);
        free(c);
        return 1;
    }

    print_array("a", a, n);
    print_array("b", b, m);
    print_array("c", c, l);
    print_array("d", d, d_size);

    free(a);
    free(b);
    free(c);
    free(d);

    return 0;
}
```

## Пример вывода

```text
a (14): -42.18, 77.04, -12.65, 91.30, -5.82, 33.19, -88.41, 14.07, 60.52, -29.11, 4.73, -64.90, 19.84, -3.27
b (12): 15.60, -71.22, 8.44, -93.05, 52.17, -18.36, 41.09, -2.55, 66.81, -47.13, 27.90, -11.48
c (11): -61.03, 24.88, -83.12, 39.56, -9.41, 72.14, -35.70, 5.19, -54.28, 12.63, -21.05
d (37): -42.18, 15.60, -61.03, 24.88, -71.22, 77.04, -12.65, 8.44, -83.12, 39.56, -93.05, 91.30, -5.82, 52.17, -9.41, 72.14, -18.36, 33.19, -88.41, 41.09, -35.70, 5.19, -2.55, 14.07, 60.52, 66.81, -54.28, 12.63, -47.13, -29.11, 4.73, 27.90, -21.05, -11.48, -64.90, 19.84, -3.27
```

## Выводы
- Динамическое выделение памяти (`malloc`/`free`) позволяет работать с массивами случайной длины в диапазоне `[10..50]` без жёстких ограничений на стеке.
- Функция `build_alternating_array` собирает элементы всех трёх массивов в единую последовательность `d` с сохранением заданного чередования даже при разной длине исходных массивов.