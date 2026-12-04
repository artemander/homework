# Домашнее задание №9 (Рисование фигуры из символов)

## Условие / Описание
Программа выводит в консоль геометрическую фигуру, состоящую из двух пересекающихся квадратов (верхнего левого со стороной `side1` и нижнего правого со стороной `side3`) с пустой областью пересечения в центре (сторона `side2`) из заданного пользователем символа.

## Исходный код (`main.c`)

```c
#include <locale.h>
#include <stdio.h>


int main() {
    setlocale(LC_ALL, "RUS");
    char symbol;
    int side1, side2, side3;

    printf("Введите символ для рисования (например *): ");
    scanf("%c", &symbol);

    printf("Введите сторону 1 (верхний левый квадрат): ");
    scanf("%d", &side1);

    printf("Введите сторону 2 (центральный/пересечение): ");
    scanf("%d", &side2);

    printf("Введите сторону 3 (нижний правый квадрат): ");
    scanf("%d", &side3);

    int total_width = (side1 > side2) ? (side1 + side3 - side2) : side3;
    int total_height = (side1 > side2) ? (side1 + side3 - side2) : side3;

    printf("\n");

    for (int y = 0; y < total_height; y++) {
        for (int x = 0; x < total_width; x++) {

            int in_square1 = (x < side1 && y < side1);
            int in_square2 = (x >= (side1 - side2) && x < side1 && y >= (side1 - side2) && y < side1);
            int in_square3 = (x >= (side1 - side2) && y >= (side1 - side2));

            if (in_square2) {
                printf(" ");
            } else if (in_square1) {
                printf("%c", symbol);
            } else if (in_square3 && (x - (side1 - side2) < side3) && (y - (side1 - side2) < side3)) {
                printf("%c", symbol);
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }

    return 0;
}
```

## Блок-схема

![Блок-схема программы](./9.jpg)

## Пример работы программы

```text
Введите символ для рисования (например *): *
Введите сторону 1 (верхний левый квадрат): 4
Введите сторону 2 (центральный/пересечение): 2
Введите сторону 3 (нижний правый квадрат): 4

****  
****  
**  **
**  **
  ****
  ****
```

## Вывод
В ходе выполнения работы были отработаны навыки работы с вложенными циклами `for` и условными операторами для посимвольного вывода двумерных фигур в консоль на языке C.
