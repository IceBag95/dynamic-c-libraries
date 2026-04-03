#ifndef DYNAMIC_LINKED_LIST
#define DYNAMIC_LINKED_LIST
#include <stdlib.h>
#include <stdio.h>

// Integer Linked List
typedef struct Node_int {
    int value;
    struct Node_int* next;
} Node_int;

typedef struct List_int {
    Node_int* head;
    Node_int* tail;
    int size;
} List_int;

// Float Linked List
typedef struct Node_float {
    float value;
    struct Node_float* next;
} Node_float;

typedef struct List_float {
    Node_float* head;
    Node_float* tail;
    int size;
} List_float;

// String Linked List
typedef struct Node_string {
    char* value;
    struct Node_string* next;
} Node_string;

typedef struct List_string {
    Node_string* head;
    Node_string* tail;
    int size;
} List_string;

// Convenience macros for type access
#define List(type) List_##type
#define Node(type) Node_##type

// Function declarations for int LinkedList
List_int* create_linkedlist_int();
void destroy_linkedlist_int(List_int* list);
void linked_list_i_append(List_int* list, int value);
void linked_list_i_insert(List_int* list, int index, int value);
void linked_list_i_pop(List_int* list, int index);
int linked_list_i_get(List_int* list, int index);
void print_linkedlist_int(List_int* list);

// Function declarations for float LinkedList
List_float* create_linkedlist_float();
void destroy_linkedlist_float(List_float* list);
void linked_list_f_append(List_float* list, float value);
void linked_list_f_insert(List_float* list, int index, float value);
void linked_list_f_pop(List_float* list, int index);
float linked_list_f_get(List_float* list, int index);
void print_linkedlist_float(List_float* list);

// Function declarations for string LinkedList
List_string* create_linkedlist_string();
void destroy_linkedlist_string(List_string* list);
void linked_list_s_append(List_string* list, const char* value);
void linked_list_s_insert(List_string* list, int index, const char* value);
void linked_list_s_pop(List_string* list, int index);
char* linked_list_s_get(List_string* list, int index);
void print_linkedlist_string(List_string* list);

// Generic dispatch macros for backwards compatibility
#define append(list, value) _Generic((list), \
    List_int*: linked_list_i_append, \
    List_float*: linked_list_f_append, \
    List_string*: linked_list_s_append, \
    default: (void)0 \
)(list, value)

#define insert(list, index, value) _Generic((list), \
    List_int*: linked_list_i_insert, \
    List_float*: linked_list_f_insert, \
    List_string*: linked_list_s_insert, \
    default: (void)0 \
)(list, index, value)

#define pop(list, index) _Generic((list), \
    List_int*: linked_list_i_pop, \
    List_float*: linked_list_f_pop, \
    List_string*: linked_list_s_pop, \
    default: (void)0 \
)(list, index)

#define create_list(name, type) \
    List(type)* name = create_linkedlist_##type(); \
    if (!name) { \
        printf("Failed to create linkedlist\n"); \
    }

#endif