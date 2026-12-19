# Запись массива структур «Поезд» в файл и фильтрация по времени в пути

## Условие / Описание
Программа реализует работу с массивом структур `Train` (вариант 2: номер поезда, пункт и время отправления, пункт и время прибытия), сохраняет записи в текстовый файл `trains.txt` через функцию `writefile`, выводит все поезда и отдельно отображает те, время в пути которых превышает 7 часов 20 минут.

## Исходный код (`main.c`)

```c
#include <stdio.h>
#include <string.h>
#include <windows.h>

#define MAX_CITY_LEN 64
#define TRAIN_COUNT 3

typedef struct {
    int hour;
    int minute;
} TimeHM;

typedef struct {
    int number;
    char arrival_station[MAX_CITY_LEN];
    TimeHM arrival_time;
    char departure_station[MAX_CITY_LEN];
    TimeHM departure_time;
} Train;

static int travel_minutes(Train t) {
    int dep = t.departure_time.hour * 60 + t.departure_time.minute;
    int arr = t.arrival_time.hour * 60 + t.arrival_time.minute;
    if (arr < dep) {
        arr += 24 * 60;
    }
    return arr - dep;
}

static int writefile(const char *fname, const Train *trains, int size) {
    FILE *out = fopen(fname, "w");
    if (out == NULL) {
        printf("Ошибка открытия файла для записи\n");
        return 0;
    }

    for (int i = 0; i < size; i++) {
        fprintf(out, "%d;%s;%d;%d;%s;%d;%d\n",
                trains[i].number,
                trains[i].departure_station,
                trains[i].departure_time.hour,
                trains[i].departure_time.minute,
                trains[i].arrival_station,
                trains[i].arrival_time.hour,
                trains[i].arrival_time.minute);
    }

    fclose(out);
    return 1;
}

static void print_train(Train t) {
    int mins = travel_minutes(t);
    printf("Поезд №%d | Отправление: %s (%02d:%02d) | Прибытие: %s (%02d:%02d) | В пути: %d ч %02d мин\n",
           t.number,
           t.departure_station, t.departure_time.hour, t.departure_time.minute,
           t.arrival_station, t.arrival_time.hour, t.arrival_time.minute,
           mins / 60, mins % 60);
}

int main(void) {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    Train trains[TRAIN_COUNT];

    for (int i = 0; i < TRAIN_COUNT; i++) {
        printf("\nПоезд %d:\n", i + 1);
        printf("Номер поезда: ");
        scanf("%d", &trains[i].number);

        printf("Пункт отправления: ");
        scanf(" %63s", trains[i].departure_station);

        printf("Время отправления (ч мм): ");
        scanf("%d %d", &trains[i].departure_time.hour, &trains[i].departure_time.minute);

        printf("Пункт прибытия: ");
        scanf(" %63s", trains[i].arrival_station);

        printf("Время прибытия (ч мм): ");
        scanf("%d %d", &trains[i].arrival_time.hour, &trains[i].arrival_time.minute);
    }

    if (!writefile("trains.txt", trains, TRAIN_COUNT)) {
        return 1;
    }

    printf("\nВсе поезда:\n");
    for (int i = 0; i < TRAIN_COUNT; i++) {
        print_train(trains[i]);
    }

    const int threshold = 7 * 60 + 20;
    int found = 0;

    printf("\nПоезда со временем в пути более 7 ч 20 мин:\n");
    for (int i = 0; i < TRAIN_COUNT; i++) {
        if (travel_minutes(trains[i]) > threshold) {
            print_train(trains[i]);
            found = 1;
        }
    }

    if (!found) {
        printf("Таких поездов нет.\n");
    }

    return 0;
}
```

## Блок-схема

![Блок-схема программы](./19.jpeg)

## Пример работы программы

```text
Поезд 1:
Номер поезда: 102
Пункт отправления: Москва
Время отправления (ч мм): 08 00
Пункт прибытия: Казань
Время прибытия (ч мм): 19 30

Все поезда:
Поезд №102 | Отправление: Москва (08:00) | Прибытие: Казань (19:30) | В пути: 11 ч 30 мин

Поезда со временем в пути более 7 ч 20 мин:
Поезд №102 | Отправление: Москва (08:00) | Прибытие: Казань (19:30) | В пути: 11 ч 30 мин
```

## Вывод
В ходе выполнения работы отработаны сериализация массива структур в текстовый файл с помощью `fopen`/`fprintf`, расчёт длительности поездки с учётом перехода через полночь и фильтрация записей по заданному порогу времени.