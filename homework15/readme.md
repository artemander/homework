# Подсчёт учеников в параллели 5-х классов

## Условие / Описание
Программа моделирует численность учеников в школе с 1-й по 11-ю параллель (по 4 класса в каждой) в виде двумерного массива `school[11][4]`, заполняет его случайными значениями в диапазоне от 15 до 35, выводит сводную таблицу и вычисляет общее число учеников в параллели 5-х классов. Для корректного отображения кириллицы в консоли Windows используется `SetConsoleOutputCP(CP_UTF8)` и `SetConsoleCP(CP_UTF8)`.

## Блок-схема

![Блок-схема программы](./15.jpeg)

## Исходный код (`main.c`)

```c
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <windows.h>

#define PARALLELS 11
#define CLASSES 4
#define MIN_STUDENTS 15
#define MAX_STUDENTS 35

int main(void) {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
    srand((unsigned int)time(NULL));

    int school[PARALLELS][CLASSES];

    for (int i = 0; i < PARALLELS; i++) {
        for (int j = 0; j < CLASSES; j++) {
            school[i][j] = MIN_STUDENTS + rand() % (MAX_STUDENTS - MIN_STUDENTS + 1);
        }
    }

    printf("Количество учеников по параллелям (1..11) и классам (1..4):\n");
    for (int i = 0; i < PARALLELS; i++) {
        printf("%2d параллель: ", i + 1);
        for (int j = 0; j < CLASSES; j++) {
            printf("%4d", school[i][j]);
        }
        printf("\n");
    }

    int total_5th = 0;
    for (int j = 0; j < CLASSES; j++) {
        total_5th += school[4][j];
    }

    printf("\nОбщее число учеников в параллели 5-х классов: %d\n", total_5th);

    return 0;
}
```

## Пример работы программы

```text
Количество учеников по параллелям (1..11) и классам (1..4):
 1 параллель:   24  19  31  28
...
 5 параллель:   22  27  18  30
...
11 параллель:   16  25  29  21

Общее число учеников в параллели 5-х классов: 97
```

## Вывод
В ходе выполнения задания отработаны работа с двумерными статическими массивами в C, генерация случайных чисел в заданном диапазоне и суммирование элементов конкретной строки (индекс `4` соответствует 5-й параллели).