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