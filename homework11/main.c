#include <stdio.h>
#include <locale.h>

#define MAX_N 100

int main() {
    setlocale(LC_ALL, "Russian");

    int arr[MAX_N];
    int n;

    printf("Введите количество элементов массива n (не более %d): ", MAX_N);
    scanf("%d", &n);

    if (n <= 0 || n > MAX_N) {
        printf("Некорректный размер массива.\n");
        return 1;
    }

    printf("Введите %d целых чисел:\n", n);
    for (int i = 0; i < n; i++) {
        printf("arr[%d] = ", i);
        scanf("%d", &arr[i]);
    }

    int first_zero = -1;
    int last_zero = -1;

    for (int i = 0; i < n; i++) {
        if (arr[i] == 0) {
            if (first_zero == -1) {
                first_zero = i;
            }
            last_zero = i;
        }
    }

    if (first_zero == -1 || first_zero == last_zero) {
        printf("В массиве недостаточно нулевых элементов (нужно минимум два).\n");
    } else {
        int count_between = last_zero - first_zero - 1;
        printf("Количество элементов между первым и последним нулевыми элементами: %d\n", count_between);
    }

    return 0;
}