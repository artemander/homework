#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <windows.h>

typedef void (*sort_fn)(int *, int);

void sort_select(int *a, int n) {
    for (int i = 0; i < n - 1; i++) {
        int imax = i;
        for (int j = i + 1; j < n; j++) {
            if (a[j] > a[imax]) {
                imax = j;
            }
        }
        int temp = a[i];
        a[i] = a[imax];
        a[imax] = temp;
    }
}

void sort_bubble(int *a, int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - 1 - i; j++) {
            if (a[j] > a[j + 1]) {
                int temp = a[j];
                a[j] = a[j + 1];
                a[j + 1] = temp;
            }
        }
    }
}

void sort_kokteil(int *a, int n) {
    int left = 0;
    int right = n - 1;
    int swapped = 1;

    while (left < right && swapped) {
        swapped = 0;
        for (int i = left; i < right; i++) {
            if (a[i] > a[i + 1]) {
                int temp = a[i];
                a[i] = a[i + 1];
                a[i + 1] = temp;
                swapped = 1;
            }
        }
        right--;

        for (int i = right; i > left; i--) {
            if (a[i - 1] > a[i]) {
                int temp = a[i - 1];
                a[i - 1] = a[i];
                a[i] = temp;
                swapped = 1;
            }
        }
        left++;
    }
}

void sort_insert(int *a, int n) {
    for (int i = 1; i < n; i++) {
        int temp = a[i];
        int j = i;
        while (j > 0 && a[j - 1] > temp) {
            a[j] = a[j - 1];
            j--;
        }
        a[j] = temp;
    }
}

static void fill_array(int *a, int n, int type) {
    for (int i = 0; i < n; i++) {
        a[i] = (rand() % 20001) - 10000;
    }

    if (type == 1) {
        sort_insert(a, n);
        int swaps = n / 4;
        for (int s = 0; s < swaps; s++) {
            int i = rand() % n;
            int j = rand() % n;
            int t = a[i];
            a[i] = a[j];
            a[j] = t;
        }
    } else if (type == 2) {
        sort_insert(a, n);
        for (int i = 0; i < n / 2; i++) {
            int t = a[i];
            a[i] = a[n - 1 - i];
            a[n - 1 - i] = t;
        }
    } else if (type == 3) {
        sort_insert(a, n);
        for (int i = 0; i < n; i++) {
            int shift = (rand() % 11) - 5;
            int j = i + shift;
            if (j < 0) j = 0;
            if (j >= n) j = n - 1;
            int t = a[i];
            a[i] = a[j];
            a[j] = t;
        }
    }
}

static double bench(sort_fn fn, const int *base, int n, int runs) {
    int *buf = (int *)malloc((size_t)n * sizeof(int));
    if (buf == NULL) return -1.0;

    clock_t total = 0;
    for (int r = 0; r < runs; r++) {
        for (int i = 0; i < n; i++) buf[i] = base[i];
        clock_t t0 = clock();
        fn(buf, n);
        total += clock() - t0;
    }

    free(buf);
    return (double)total / (double)CLOCKS_PER_SEC / (double)runs;
}

int main(void) {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
    srand(42u);

    const int sizes[3] = {100, 1000, 10000};
    const int runs[3] = {50, 50, 10};
    const char *types[4] = {
        "Случайный",
        "Частично отсортированный",
        "Обратно отсортированный",
        "Почти отсортированный"
    };
    const char *names[4] = {"Выбором", "Пузырьковая", "Коктельная", "Вставками"};
    sort_fn algos[4] = {sort_select, sort_bubble, sort_kokteil, sort_insert};

    printf("Алгоритм | Размер | Тип данных | Время (с) | Относительная скорость\n");

    for (int s = 0; s < 3; s++) {
        int n = sizes[s];
        int *base = (int *)malloc((size_t)n * sizeof(int));
        if (base == NULL) return 1;

        for (int tp = 0; tp < 4; tp++) {
            fill_array(base, n, tp);
            double t[4];
            double best = 1e18;

            for (int a = 0; a < 4; a++) {
                t[a] = bench(algos[a], base, n, runs[s]);
                if (t[a] < best) best = t[a];
            }

            for (int a = 0; a < 4; a++) {
                double rel = (best > 0.0) ? (t[a] / best) : 1.0;
                printf("%s | %d | %s | %.6f | %.2fx\n",
                       names[a], n, types[tp], t[a], rel);
            }
        }
        free(base);
    }

    return 0;
}