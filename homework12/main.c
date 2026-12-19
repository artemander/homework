#include <stdio.h>
#include <stddef.h>
#include <wchar.h>
#include <stdlib.h>
#include <locale.h>

#define TYPE_SIZE(T) ((size_t)((const char *)(&(T[1])) - (const char *)(&(T[0]))))

int main(void) {
    setlocale(LC_ALL, "Russian");
    system("chcp 65001");

    char v_char[2];
    short int v_short[2];
    unsigned short int v_ushort[2];
    int v_int[2];
    unsigned char v_uchar[2];
    wchar_t v_wchar[2];
    long long int v_llong[2];
    size_t v_size[2];
    float v_float[2];
    double v_double[2];
    signed int v_sint[2];

    printf("1) char: %zu байт\n", TYPE_SIZE(v_char));
    printf("2) short int: %zu байт\n", TYPE_SIZE(v_short));
    printf("3) unsigned short int: %zu байт\n", TYPE_SIZE(v_ushort));
    printf("4) int: %zu байт\n", TYPE_SIZE(v_int));
    printf("5) unsigned char: %zu байт\n", TYPE_SIZE(v_uchar));
    printf("6) wchar_t: %zu байт\n", TYPE_SIZE(v_wchar));
    printf("7) long long int: %zu байт\n", TYPE_SIZE(v_llong));
    printf("8) size_t: %zu байт\n", TYPE_SIZE(v_size));
    printf("9) float: %zu байт\n", TYPE_SIZE(v_float));
    printf("10) double: %zu байт\n", TYPE_SIZE(v_double));
    printf("11) signed int: %zu байт\n", TYPE_SIZE(v_sint));

    return 0;
}