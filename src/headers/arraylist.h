#ifndef DYNAMIC_ARRAYLIST
#define DYNAMIC_ARRAYLIST
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#define INITIAL_CAPACITY 10

// Integer ArrayList
typedef struct ArrayList_int {
    int* data;
    int size;
    int capacity;
} ArrayList_int;

// Float ArrayList
typedef struct ArrayList_float {
    float* data;
    int size;
    int capacity;
} ArrayList_float;

// String ArrayList
typedef struct ArrayList_string {
    char** data;
    int size;
    int capacity;
} ArrayList_string;

// Function declarations for int ArrayList
ArrayList_int* create_arraylist_int();
void destroy_arraylist_int(ArrayList_int* list);
void array_list_i_append(ArrayList_int* list, int value);
void array_list_i_insert(ArrayList_int* list, int index, int value);
void array_list_i_pop(ArrayList_int* list, int index);
int array_list_i_get(ArrayList_int* list, int index);
void print_arraylist_int(ArrayList_int* list);

// Function declarations for float ArrayList
ArrayList_float* create_arraylist_float();
void destroy_arraylist_float(ArrayList_float* list);
void array_list_f_append(ArrayList_float* list, float value);
void array_list_f_insert(ArrayList_float* list, int index, float value);
void array_list_f_pop(ArrayList_float* list, int index);
float array_list_f_get(ArrayList_float* list, int index);
void print_arraylist_float(ArrayList_float* list);

// Function declarations for string ArrayList
ArrayList_string* create_arraylist_string();
void destroy_arraylist_string(ArrayList_string* list);
void array_list_s_append(ArrayList_string* list, const char* value);
void array_list_s_insert(ArrayList_string* list, int index, const char* value);
void array_list_s_pop(ArrayList_string* list, int index);
char* array_list_s_get(ArrayList_string* list, int index);
void print_arraylist_string(ArrayList_string* list);

#endif