#include <stdio.h>
#include <math.h>
#include <locale.h>

#define N 1000
#define M_PI 3.14159265358979323846

double calc_func(double x) {
    double c = cos(M_PI * x);
    return (x * x) - (c * c);
}

double* full_elements(double *ptr_array, int n) {
    double x_start = 1.0;
    double x_end = 3.0;
    double step = (n > 1) ? ((x_end - x_start) / (n - 1)) : 0.0;

    for (int i = 0; i < n; i++) {
        double x = x_start + i * step;
        ptr_array[i] = calc_func(x);
    }
    return ptr_array;
}

int put_elements(double *ptr_array, int n) {
    for (int i = 0; i < n; i++) {
        printf("[%d] = %.4f\n", i, ptr_array[i]);
    }
    return n;
}

double max_in_interval(double *ptr_array, int n, int k, int m) {
    if (n <= 0 || k < 0 || m >= n || k > m) {
        return NAN;
    }
    double max_val = ptr_array[k];
    for (int i = k + 1; i <= m; i++) {
        if (ptr_array[i] > max_val) {
            max_val = ptr_array[i];
        }
    }
    return max_val;
}

int main(void) {
    setlocale(LC_ALL, "Russian");

    double array[N];
    int size;
    int k, m;

    printf("Введите размер массива > ");
    if (scanf("%d", &size) != 1 || size <= 0 || size > N) {
        printf("Некорректный размер массива.\n");
        return 1;
    }

    full_elements(array, size);
    printf("\nЭлементы массива:\n");
    put_elements(array, size);

    printf("\nВведите границы интервала индексов K и M > ");
    if (scanf("%d %d", &k, &m) != 2) {
        printf("Ошибка ввода границ интервала.\n");
        return 1;
    }

    double result = max_in_interval(array, size, k, m);
    if (!isnan(result)) {
        printf("Максимальное значение на интервале [%d, %d]: %.4f\n", k, m, result);
    } else {
        printf("Некорректные границы интервала [%d, %d] для массива размера %d.\n", k, m, size);
    }

    return 0;
}