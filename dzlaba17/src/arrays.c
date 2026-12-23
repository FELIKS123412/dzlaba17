#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include "arrays.h"

double calculate(double x) {
    double c = cos(1.04 * x);
    return x - 3.0 * c * c;
}

double* full_elements(double* ptr_array, int size) {
    double step = (size > 1) ? (B - A) / (size - 1) : 0.0;
    for (int i = 0; i < size; i++) {
        ptr_array[i] = calculate(A + i * step);
    }
    return ptr_array;
}

double* calc_elements(double* ptr_array, int size) {
    double* new_array = (double*)malloc(size * sizeof(double));
    if (new_array == NULL) {
        return NULL;
    }
    for (int i = 0; i < size; i++) {
        new_array[i] = ptr_array[i] - CALC_SUB;
    }
    return new_array;
}

int put_elements(double* ptr_array, int size) {
    for (int i = 0; i < size; i++) {
        printf("[%d] -> %.2lf\n", i, ptr_array[i]);
    }
    return size;
}

int get_min_pos(const double arr[], int len) {
    if (arr == NULL || len <= 0) {
        return -1;
    }
    int best_pos = 0;
    for (int pos = 1; pos < len; pos++) {
        if (arr[pos] < arr[best_pos]) {
            best_pos = pos;
        }
    }
    return best_pos;
}

int copyArray(double* src, int dst, int n) {
    if (src == NULL || n <= 0 || dst <= 0) {
        return 0;
    }
    if (dst > n) {
        dst = n;
    }
    double* front = src;
    const double* back = src + (n - dst);
    int count = 0;
    for (int i = 0; i < dst; i++, front++, back++) {
        if (*front < *back) {
            *front = *back;
            count += 1;
        }
    }
    return count;
}

double sum_elements(double* begin, double* end) {
    double sum = 0.0;
    for (double* p = begin; p <= end; p++) {
        sum += *p;
    }
    return sum;
}

int find_element(double* ptr_array, int n, double element) {
    for (int i = 0; i < n; i++) {
        if (fabs(ptr_array[i] - element) < 0.009) {
            return i;
        }
    }
    return -1;
}

int min_in_value_range(double* ptr_array, int n, double low, double high, double* out_min) {
    if (ptr_array == NULL || out_min == NULL || n <= 0 || low > high) {
        return 0;
    }
    int found = 0;
    double best = 0.0;
    for (int i = 0; i < n; i++) {
        if (ptr_array[i] >= low && ptr_array[i] <= high) {
            if (!found || ptr_array[i] < best) {
                best = ptr_array[i];
                found = 1;
            }
        }
    }
    if (found) {
        *out_min = best;
    }
    return found;
}

int delete_k(double* ptr_arr, int size, int k) {
    if (k < 0 || k >= size) {
        return size;
    }
    for (int i = k; i < size - 1; i++) {
        ptr_arr[i] = ptr_arr[i + 1];
    }
    return size - 1;
}

int delete_min_and_max(double** ptr_arr, int size) {
    if (ptr_arr == NULL || *ptr_arr == NULL || size <= 0) {
        return size;
    }
    int min_idx = 0;
    int max_idx = 0;
    for (int i = 1; i < size; i++) {
        if ((*ptr_arr)[i] < (*ptr_arr)[min_idx]) min_idx = i;
        if ((*ptr_arr)[i] > (*ptr_arr)[max_idx]) max_idx = i;
    }
    if (min_idx != max_idx) {
        int hi = (min_idx > max_idx) ? min_idx : max_idx;
        int lo = (min_idx < max_idx) ? min_idx : max_idx;
        size = delete_k(*ptr_arr, size, hi);
        size = delete_k(*ptr_arr, size, lo);
    }
    else {
        size = delete_k(*ptr_arr, size, min_idx);
    }
    if (size == 0) {
        free(*ptr_arr);
        *ptr_arr = NULL;
    }
    else {
        double* tmp = (double*)realloc(*ptr_arr, size * sizeof(double));
        if (tmp != NULL) {
            *ptr_arr = tmp;
        }
    }
    return size;
}

double* insert_around_min(double* ptr_arr, int* size, double value) {
    if (ptr_arr == NULL || size == NULL || *size <= 0) {
        return ptr_arr;
    }
    int min_idx = get_min_pos(ptr_arr, *size);
    int new_size = *size + 2;
    double* tmp = (double*)realloc(ptr_arr, new_size * sizeof(double));
    if (tmp == NULL) {
        puts("error");
        return ptr_arr;
    }
    ptr_arr = tmp;
    for (int i = *size - 1; i > min_idx; i--) {
        ptr_arr[i + 2] = ptr_arr[i];
    }
    ptr_arr[min_idx + 2] = value;
    ptr_arr[min_idx + 1] = ptr_arr[min_idx];
    ptr_arr[min_idx] = value;
    *size = new_size;
    return ptr_arr;
}

double* slice_from_first_local_max(double* src, int n, int* out_size) {
    *out_size = 0;
    if (src == NULL || n < 3) {
        return NULL;
    }
    int found = 0;
    int count = 0;
    double* res = NULL;
    for (int i = 1; i < n; i++) {
        if (!found) {
            if (i < n - 1 && src[i] > src[i - 1] && src[i] > src[i + 1]) {
                found = 1;
            }
            else {
                continue;
            }
        }
        double* tmp = (double*)realloc(res, (count + 1) * sizeof(double));
        if (tmp == NULL) {
            free(res);
            *out_size = 0;
            return NULL;
        }
        res = tmp;
        res[count++] = src[i];
    }
    *out_size = count;
    return res;
}
