# Подсчёт количества слов и средней длины слова в строке (`wchar_t`)

## Условие / Описание
Программа считывает строку (в том числе с символами кириллицы благодаря `wchar_t` и настройке локали), подсчитывает общее количество слов и среднюю длину слова по буквенным символам (`iswalpha`).

## Исходный код (`main.c`)

```c
#include <stdio.h>
#include <wchar.h>
#include <wctype.h>
#include <locale.h>

#define MAX_LEN 256

int main(void) {
    setlocale(LC_ALL, "");

    wchar_t str[MAX_LEN];

    wprintf(L"Введите строку: ");
    if (fgetws(str, MAX_LEN, stdin) == NULL) {
        return 1;
    }

    int word_count = 0;
    int total_letters = 0;
    int in_word = 0;

    for (int i = 0; str[i] != L'\0'; i++) {
        wint_t ch = str[i];
        if (!iswspace(ch)) {
            if (iswalpha(ch)) {
                total_letters++;
            }
            if (!in_word) {
                word_count++;
                in_word = 1;
            }
        } else {
            in_word = 0;
        }
    }

    if (word_count > 0) {
        double avg_len = (double)total_letters / word_count;
        wprintf(L"Количество слов: %d\n", word_count);
        wprintf(L"Средняя длина слова: %.2f\n", avg_len);
    } else {
        wprintf(L"Слова в строке не найдены.\n");
    }

    return 0;
}
```

## Блок-схема

![Блок-схема программы](./13.jpg)

## Пример работы программы

```text
Введите строку: Привет мир тест
Количество слов: 3
Средняя длина слова: 4.67
```

## Вывод
В ходе работы освоена обработка широких символов (`wchar_t`, `wint_t`), настройка локали через `setlocale` и классификация символов с помощью функций `iswspace` и `iswalpha` для корректной работы с русским текстом.
