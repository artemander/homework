# Домашнее задание №10 (Работа с двумя квадратами: расчёт площади, отрисовка, сравнение)

## Условие / Описание
Консольная программа с меню для работы с двумя квадратами по заданным сторонам и символу отрисовки: вычисление суммарной площади, вывод определения, построение фигуры из символов и сравнение площадей квадратов.

## Исходный код (`main.c`)

```c
#include <locale.h>
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

float area_two_squares(float a1, float a2) {
    return a1 * a1 + a2 * a2;
}

void draw_two_squares(int a1, int a2, char sym) {
    int i, j;
    int size = (a1 > a2 ? a1 : a2) + 1;
    
    for (i = 0; i < size; i++) {
        for (j = 0; j < size; j++) {
            if (i < a1 && j < a1) {
                printf("%c", sym);
            } else if (i >= 1 && i < a2 + 1 && j >= 1 && j < a2 + 1) {
                if (i < a1 && j < a1) {
                    printf("%c", sym);
                } else {
                    printf("%c", sym);
                }
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

void print_definition() {
    printf("Два квадрата — это геометрическая фигура, состоящая из двух квадратов.\n");
}

int compare_two_squares(float a1, float a2) {
    float s1 = a1 * a1;
    float s2 = a2 * a2;
    if (s1 > s2) return 1;
    if (s1 < s2) return -1;
    return 0;
}

int main() {
    setlocale(LC_ALL, "rus");
    float a1, a2;
    char sym;
    int choice;

    printf("Введите сторону первого квадрата: ");
    scanf("%f", &a1);
    printf("Введите сторону второго квадрата: ");
    scanf("%f", &a2);
    printf("Введите символ для рисования: ");
    scanf(" %c", &sym);

    do {
        printf("\n--- Меню ---\n");
        printf("1. Рассчитать площадь\n");
        printf("2. Вывести определение фигуры\n");
        printf("3. Нарисовать фигуру\n");
        printf("4. Сравнить два квадрата по площади\n");
        printf("0. Выход\n");
        printf("Выберите действие: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Площадь: %.2f\n", area_two_squares(a1, a2));
                break;
            case 2:
                print_definition();
                break;
            case 3:
                draw_two_squares((int)a1, (int)a2, sym);
                break;
            case 4: {
                int res = compare_two_squares(a1, a2);
                if (res == 1) printf("Первый квадрат больше.\n");
                else if (res == -1) printf("Второй квадрат больше.\n");
                else printf("Квадраты равны.\n");
                break;
            }
            case 0:
                printf("Выход.\n");
                break;
            default:
                printf("Неверный выбор.\n");
        }
    } while (choice != 0);

    return 0;
}
```

## Блок-схема

![Блок-схема программы](./10.jpg)

## Пример работы программы

```text
Введите сторону первого квадрата: 4
Введите сторону второго квадрата: 2
Введите символ для рисования: *

--- Меню ---
1. Рассчитать площадь
2. Вывести определение фигуры
3. Нарисовать фигуру
4. Сравнить два квадрата по площади
0. Выход
Выберите действие: 1
Площадь: 20.00

Выберите действие: 4
Первый квадрат больше.

Выберите действие: 0
Выход.
```

## Вывод
В работе реализована декомпозиция программы на пользовательские функции (`area_two_squares`, `draw_two_squares`, `print_definition`, `compare_two_squares`) и организован интерактивный цикл меню с использованием конструкции `switch`.
