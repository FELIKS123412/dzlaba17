#ifndef ARRAYS_H
#define ARRAYS_H

#define A 0.0
#define B 2.0
#define CALC_SUB 1.0
#define INSERT_VAL -999.0

double calculate(double x);
double* full_elements(double* ptr_array, int size);
double* calc_elements(double* ptr_array, int size);
int put_elements(double* ptr_array, int size);

int get_min_pos(const double arr[], int len);
int copyArray(double* src, int dst, int n);

double sum_elements(double* begin, double* end);
int find_element(double* ptr_array, int n, double element);
int min_in_value_range(double* ptr_array, int n, double low, double high, double* out_min);

int delete_k(double* ptr_arr, int size, int k);
int delete_min_and_max(double** ptr_arr, int size);
double* insert_around_min(double* ptr_arr, int* size, double value);
double* slice_from_first_local_max(double* src, int n, int* out_size);

#endif
