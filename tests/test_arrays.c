#define _CRT_SECURE_NO_WARNINGS
#undef NDEBUG
#include <assert.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include "../dzlaba17/src/arrays.h"

#define TEST_EPS 1e-9

int main(void) {
    double a[3];
    assert(fabs(calculate(0.0) - (-3.0)) < TEST_EPS);
    assert(full_elements(a, 3) == a);
    assert(fabs(a[0] - (-3.0)) < TEST_EPS);

    double* c = calc_elements(a, 3);
    assert(c != NULL);
    assert(fabs(c[0] - (-4.0)) < TEST_EPS);
    free(c);

    double arr[5] = { 1.0, 10.0, 3.0, 5.0, 2.0 };
    assert(get_min_pos(arr, 5) == 0);
    assert(fabs(sum_elements(&arr[1], &arr[3]) - 18.0) < TEST_EPS);
    assert(find_element(arr, 5, 3.0) == 2);
    assert(find_element(arr, 5, 99.0) == -1);

    double min_v = 0.0;
    assert(min_in_value_range(arr, 5, 2.0, 6.0, &min_v) == 1);
    assert(fabs(min_v - 2.0) < TEST_EPS);
    assert(min_in_value_range(arr, 5, 50.0, 60.0, &min_v) == 0);

    assert(copyArray(arr, 2, 5) == 1);
    assert(fabs(arr[0] - 5.0) < TEST_EPS);

    int n = 5;
    double* dyn = (double*)malloc(n * sizeof(double));
    assert(dyn != NULL);
    dyn[0] = 1.0; dyn[1] = 5.0; dyn[2] = 2.0; dyn[3] = 8.0; dyn[4] = 3.0;

    int sn = 0;
    double* s = slice_from_first_local_max(dyn, n, &sn);
    assert(s != NULL && sn == 4);
    assert(fabs(s[0] - 5.0) < TEST_EPS && fabs(s[3] - 3.0) < TEST_EPS);
    free(s);

    double mono[3] = { 1.0, 2.0, 3.0 };
    assert(slice_from_first_local_max(mono, 3, &sn) == NULL && sn == 0);

    dyn = insert_around_min(dyn, &n, INSERT_VAL);
    assert(n == 7);
    assert(fabs(dyn[0] - INSERT_VAL) < TEST_EPS);
    assert(fabs(dyn[1] - 1.0) < TEST_EPS);
    assert(fabs(dyn[2] - INSERT_VAL) < TEST_EPS);

    n = delete_min_and_max(&dyn, n);
    assert(n == 5);
    free(dyn);

    printf("All unit tests passed.\n");
    return 0;
}
