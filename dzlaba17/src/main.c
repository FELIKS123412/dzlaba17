#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <locale.h>
#include "arrays.h"

int main(void) {
#ifdef _WIN32
    system("chcp 65001 > nul");
    setlocale(LC_CTYPE, ".UTF8");
    setlocale(LC_NUMERIC, "C");
#else
    setlocale(LC_CTYPE, "");
    setlocale(LC_NUMERIC, "C");
#endif

    double* ptr_array;
    int size;

    printf("Задание 1. Введите размер массива: ");
    if (scanf("%d", &size) != 1 || size <= 0) {
        printf("Ошибка: некорректный размер массива.\n");
        return -1;
    }

    ptr_array = (double*)malloc(size * sizeof(double));
    if (ptr_array == NULL) {
        puts("error");
        return -1;
    }

    full_elements(ptr_array, size);

    double* calc_array = calc_elements(ptr_array, size);
    if (calc_array == NULL) {
        puts("error");
        free(ptr_array);
        return -1;
    }

    printf("\nИсходный массив (y = x - 3*cos^2(1.04*x) на [%.1lf; %.1lf]):\n", A, B);
    put_elements(ptr_array, size);

    printf("\nНовый массив (каждый элемент уменьшен на %.1lf):\n", CALC_SUB);
    put_elements(calc_array, size);

    printf("\nДЗ 13. Элементы до первого минимального:\n");

    int min_pos = get_min_pos(ptr_array, size);
    printf("Первый минимальный элемент: %.2lf\n", ptr_array[min_pos]);
    printf("Количество элементов перед ним: %d\n", min_pos);

    printf("\nДЗ 14. Копирование последних элементов в начало, если они больше:\n");

    int dst;
    printf("Сколько последних элементов проверить: ");

    if (scanf("%d", &dst) == 1) {
        int copied = copyArray(ptr_array, dst, size);
        printf("Скопировано: %d\n", copied);
        put_elements(ptr_array, size);
    }

    printf("\nЗадание 2.1. Сумма элементов от begin до end:\n");

    int begin, end;
    printf("Введите индекс begin (от 0 до %d): ", size - 1);
    scanf("%d", &begin);
    printf("Введите индекс end (от 0 до %d): ", size - 1);
    scanf("%d", &end);

    if (begin < 0 || begin >= size || end < 0 || end >= size || begin > end) {
        printf("Ошибка: некорректные индексы.\n");
    }
    else {
        printf("Сумма на [%d, %d] = %.2lf\n", begin, end, sum_elements(ptr_array + begin, ptr_array + end));
    }

    printf("\nЗадание 2.2. Поиск элемента:\n");

    double target;
    printf("Введите искомое значение: ");

    if (scanf("%lf", &target) == 1) {
        int idx = find_element(ptr_array, size, target);
        if (idx != -1) {
            printf("Элемент %.2lf найден на индексе %d\n", target, idx);
        }
        else {
            printf("Элемент %.2lf не найден (-1)\n", target);
        }
    }

    printf("\nЗадание 2.3 (вар. 7). Минимум среди значений в интервале (A, B):\n");

    double low, high, min_val;
    printf("Введите A и B через пробел: ");
    if (scanf("%lf %lf", &low, &high) == 2) {
        if (min_in_value_range(ptr_array, size, low, high, &min_val)) {
            printf("Минимум в интервале [%.2lf, %.2lf] = %.2lf\n", low, high, min_val);
        }
        else {
            printf("Элементов в заданном интервале нет.\n");
        }
    }

    printf("\nДЗ 17 (вар. 7). Хвост начиная с первого локального максимума:\n");

    int slice_size = 0;
    double* slice = slice_from_first_local_max(ptr_array, size, &slice_size);

    if (slice == NULL || slice_size == 0) {
        printf("Локальный максимум не найден.\n");
    }
    else {
        printf("Новый массив (размер %d):\n", slice_size);
        put_elements(slice, slice_size);
        free(slice);
    }

    printf("\nЗадание 3.1 (вар. 7). Удаление минимального и максимального элементов:\n");

    size = delete_min_and_max(&ptr_array, size);
    printf("Массив после удаления (размер %d):\n", size);
    if (size > 0) {
        put_elements(ptr_array, size);
    }

    printf("\nЗадание 3.2 (вар. 7). Вставка -999 до и после минимального элемента:\n");
    if (size > 0) {
        ptr_array = insert_around_min(ptr_array, &size, INSERT_VAL);
        printf("Массив после вставки (размер %d):\n", size);
        put_elements(ptr_array, size);
    }
    else {
        printf("Массив пуст, вставка невозможна.\n");
    }

    free(ptr_array);
    free(calc_array);
    return 0;
}
