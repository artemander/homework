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