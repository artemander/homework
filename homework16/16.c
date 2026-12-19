#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <windows.h>

static double rand_double(double min_val, double max_val) {
    return min_val + (max_val - min_val) * ((double)rand() / (double)RAND_MAX);
}

static void generate_array(double *arr, int size) {
    for (int i = 0; i < size; i++) {
        arr[i] = rand_double(-100.0, 100.0);
    }
}

static void print_array(const char *name, const double *arr, int size) {
    printf("%s (%d): ", name, size);
    for (int i = 0; i < size; i++) {
        printf("%.2f", arr[i]);
        if (i + 1 < size) {
            printf(", ");
        }
    }
    printf("\n");
}

static double *build_alternating_array(
    const double *a, int n,
    const double *b, int m,
    const double *c, int l,
    int *out_size
) {
    int total = n + m + l;
    double *d = (double *)malloc((size_t)total * sizeof(double));
    if (d == NULL) {
        *out_size = 0;
        return NULL;
    }

    int ia = 0, ib = 0, ic = 0;
    int idx = 0;
    int cur = 0;
    int dir = 1;

    while (idx < total) {
        int picked = 0;

        for (int attempt = 0; attempt < 3; attempt++) {
            if (cur == 0 && ia < n) {
                d[idx++] = a[ia++];
                picked = 1;
                break;
            }
            if (cur == 1 && ib < m) {
                d[idx++] = b[ib++];
                picked = 1;
                break;
            }
            if (cur == 2 && ic < l) {
                d[idx++] = c[ic++];
                picked = 1;
                break;
            }

            if (cur == 2) {
                dir = -1;
            } else if (cur == 0) {
                dir = 1;
            }
            cur += dir;
        }

        if (!picked) {
            break;
        }

        if (cur == 2 && dir == 1) {
            dir = -1;
        } else if (cur == 0 && dir == -1) {
            dir = 1;
        } else {
            cur += dir;
        }
    }

    *out_size = idx;
    return d;
}

int main(void) {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
    srand((unsigned int)time(NULL));

    int n = 10 + rand() % 41;
    int m = 10 + rand() % 41;
    int l = 10 + rand() % 41;

    double *a = (double *)malloc((size_t)n * sizeof(double));
    double *b = (double *)malloc((size_t)m * sizeof(double));
    double *c = (double *)malloc((size_t)l * sizeof(double));

    if (a == NULL || b == NULL || c == NULL) {
        free(a);
        free(b);
        free(c);
        return 1;
    }

    generate_array(a, n);
    generate_array(b, m);
    generate_array(c, l);

    int d_size = 0;
    double *d = build_alternating_array(a, n, b, m, c, l, &d_size);
    if (d == NULL) {
        free(a);
        free(b);
        free(c);
        return 1;
    }

    print_array("a", a, n);
    print_array("b", b, m);
    print_array("c", c, l);
    print_array("d", d, d_size);

    free(a);
    free(b);
    free(c);
    free(d);

    return 0;
}