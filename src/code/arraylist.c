#include "../headers/arraylist.h"

// Helper function to resize array when capacity is exceeded
static void resize_int_arraylist(ArrayList_int* list) {
    list->capacity *= 2;
    list->data = (int*)realloc(list->data, list->capacity * sizeof(int));
    if (!list->data) {
        printf("Memory allocation failed during resize\n");
        exit(1);
    }
}

static void resize_float_arraylist(ArrayList_float* list) {
    list->capacity *= 2;
    list->data = (float*)realloc(list->data, list->capacity * sizeof(float));
    if (!list->data) {
        printf("Memory allocation failed during resize\n");
        exit(1);
    }
}

static void resize_string_arraylist(ArrayList_string* list) {
    list->capacity *= 2;
    list->data = (char**)realloc(list->data, list->capacity * sizeof(char*));
    if (!list->data) {
        printf("Memory allocation failed during resize\n");
        exit(1);
    }
}

// ============== INTEGER ARRAYLIST IMPLEMENTATION ==============

ArrayList_int* create_arraylist_int() {
    ArrayList_int* list = malloc(sizeof(ArrayList_int));
    if (!list) {
        printf("ArrayList not created. Memory allocation failed\n");
        return NULL;
    }
    
    list->data = malloc(INITIAL_CAPACITY * sizeof(int));
    if (!list->data) {
        printf("ArrayList data allocation failed\n");
        free(list);
        return NULL;
    }
    
    list->size = 0;
    list->capacity = INITIAL_CAPACITY;
    return list;
}

void destroy_arraylist_int(ArrayList_int* list) {
    if (list) {
        free(list->data);
        free(list);
    }
}

void array_list_i_append(ArrayList_int* list, int value) {
    if (!list) {
        printf("Invalid arraylist provided\n");
        return;
    }
    
    if (list->size >= list->capacity) {
        resize_int_arraylist(list);
    }
    
    list->data[list->size] = value;
    list->size++;
}

void array_list_i_insert(ArrayList_int* list, int index, int value) {
    if (!list) {
        printf("Invalid arraylist provided\n");
        return;
    }
    
    if (index < 0 || index > list->size) {
        printf("Invalid index %d for arraylist of size %d\n", index, list->size);
        return;
    }
    
    if (list->size >= list->capacity) {
        resize_int_arraylist(list);
    }
    
    // Shift elements to the right
    for (int i = list->size; i > index; i--) {
        list->data[i] = list->data[i - 1];
    }
    
    list->data[index] = value;
    list->size++;
}

void array_list_i_pop(ArrayList_int* list, int index) {
    if (!list) {
        printf("Invalid arraylist provided\n");
        return;
    }
    
    if (index <= 0) {
        printf("Cannot pop the first element (index 0). Use linked list if you need this functionality\n");
        return;
    }
    
    if (index >= list->size) {
        printf("Invalid index %d for arraylist of size %d\n", index, list->size);
        return;
    }
    
    // Shift elements to the left
    for (int i = index; i < list->size - 1; i++) {
        list->data[i] = list->data[i + 1];
    }
    
    list->size--;
}

int array_list_i_get(ArrayList_int* list, int index) {
    if (!list || index < 0 || index >= list->size) {
        printf("Invalid index or arraylist\n");
        return 0; // Default value
    }
    return list->data[index];
}

void print_arraylist_int(ArrayList_int* list) {
    if (!list) {
        printf("ArrayList is NULL\n");
        return;
    }
    
    printf("ArrayList_int [size: %d, capacity: %d]: [", list->size, list->capacity);
    for (int i = 0; i < list->size; i++) {
        printf("%d", list->data[i]);
        if (i < list->size - 1) printf(", ");
    }
    printf("]\n");
}

// ============== FLOAT ARRAYLIST IMPLEMENTATION ==============

ArrayList_float* create_arraylist_float() {
    ArrayList_float* list = malloc(sizeof(ArrayList_float));
    if (!list) {
        printf("ArrayList not created. Memory allocation failed\n");
        return NULL;
    }
    
    list->data = malloc(INITIAL_CAPACITY * sizeof(float));
    if (!list->data) {
        printf("ArrayList data allocation failed\n");
        free(list);
        return NULL;
    }
    
    list->size = 0;
    list->capacity = INITIAL_CAPACITY;
    return list;
}

void destroy_arraylist_float(ArrayList_float* list) {
    if (list) {
        free(list->data);
        free(list);
    }
}

void array_list_f_append(ArrayList_float* list, float value) {
    if (!list) {
        printf("Invalid arraylist provided\n");
        return;
    }
    
    if (list->size >= list->capacity) {
        resize_float_arraylist(list);
    }
    
    list->data[list->size] = value;
    list->size++;
}

void array_list_f_insert(ArrayList_float* list, int index, float value) {
    if (!list) {
        printf("Invalid arraylist provided\n");
        return;
    }
    
    if (index < 0 || index > list->size) {
        printf("Invalid index %d for arraylist of size %d\n", index, list->size);
        return;
    }
    
    if (list->size >= list->capacity) {
        resize_float_arraylist(list);
    }
    
    // Shift elements to the right
    for (int i = list->size; i > index; i--) {
        list->data[i] = list->data[i - 1];
    }
    
    list->data[index] = value;
    list->size++;
}

void array_list_f_pop(ArrayList_float* list, int index) {
    if (!list) {
        printf("Invalid arraylist provided\n");
        return;
    }
    
    if (index <= 0) {
        printf("Cannot pop the first element (index 0). Use linked list if you need this functionality\n");
        return;
    }
    
    if (index >= list->size) {
        printf("Invalid index %d for arraylist of size %d\n", index, list->size);
        return;
    }
    
    // Shift elements to the left
    for (int i = index; i < list->size - 1; i++) {
        list->data[i] = list->data[i + 1];
    }
    
    list->size--;
}

float array_list_f_get(ArrayList_float* list, int index) {
    if (!list || index < 0 || index >= list->size) {
        printf("Invalid index or arraylist\n");
        return 0.0f; // Default value
    }
    return list->data[index];
}

void print_arraylist_float(ArrayList_float* list) {
    if (!list) {
        printf("ArrayList is NULL\n");
        return;
    }
    
    printf("ArrayList_float [size: %d, capacity: %d]: [", list->size, list->capacity);
    for (int i = 0; i < list->size; i++) {
        printf("%.2f", list->data[i]);
        if (i < list->size - 1) printf(", ");
    }
    printf("]\n");
}

// ============== STRING ARRAYLIST IMPLEMENTATION ==============

ArrayList_string* create_arraylist_string() {
    ArrayList_string* list = malloc(sizeof(ArrayList_string));
    if (!list) {
        printf("ArrayList not created. Memory allocation failed\n");
        return NULL;
    }
    
    list->data = malloc(INITIAL_CAPACITY * sizeof(char*));
    if (!list->data) {
        printf("ArrayList data allocation failed\n");
        free(list);
        return NULL;
    }
    
    list->size = 0;
    list->capacity = INITIAL_CAPACITY;
    return list;
}

void destroy_arraylist_string(ArrayList_string* list) {
    if (list) {
        // Free each string first
        for (int i = 0; i < list->size; i++) {
            free(list->data[i]);
        }
        free(list->data);
        free(list);
    }
}

void array_list_s_append(ArrayList_string* list, const char* value) {
    if (!list) {
        printf("Invalid arraylist provided\n");
        return;
    }
    
    if (list->size >= list->capacity) {
        resize_string_arraylist(list);
    }
    
    // Allocate memory for the string copy
    list->data[list->size] = malloc((strlen(value) + 1) * sizeof(char));
    if (!list->data[list->size]) {
        printf("String allocation failed\n");
        return;
    }
    
    strcpy(list->data[list->size], value);
    list->size++;
}

void array_list_s_insert(ArrayList_string* list, int index, const char* value) {
    if (!list) {
        printf("Invalid arraylist provided\n");
        return;
    }
    
    if (index < 0 || index > list->size) {
        printf("Invalid index %d for arraylist of size %d\n", index, list->size);
        return;
    }
    
    if (list->size >= list->capacity) {
        resize_string_arraylist(list);
    }
    
    // Shift elements to the right
    for (int i = list->size; i > index; i--) {
        list->data[i] = list->data[i - 1];
    }
    
    // Allocate memory for the string copy
    list->data[index] = malloc((strlen(value) + 1) * sizeof(char));
    if (!list->data[index]) {
        printf("String allocation failed\n");
        return;
    }
    
    strcpy(list->data[index], value);
    list->size++;
}

void array_list_s_pop(ArrayList_string* list, int index) {
    if (!list) {
        printf("Invalid arraylist provided\n");
        return;
    }
    
    if (index <= 0) {
        printf("Cannot pop the first element (index 0). Use linked list if you need this functionality\n");
        return;
    }
    
    if (index >= list->size) {
        printf("Invalid index %d for arraylist of size %d\n", index, list->size);
        return;
    }
    
    // Free the string at the index
    free(list->data[index]);
    
    // Shift elements to the left
    for (int i = index; i < list->size - 1; i++) {
        list->data[i] = list->data[i + 1];
    }
    
    list->size--;
}

char* array_list_s_get(ArrayList_string* list, int index) {
    if (!list || index < 0 || index >= list->size) {
        printf("Invalid index or arraylist\n");
        return NULL;
    }
    return list->data[index];
}

void print_arraylist_string(ArrayList_string* list) {
    if (!list) {
        printf("ArrayList is NULL\n");
        return;
    }
    
    printf("ArrayList_string [size: %d, capacity: %d]: [", list->size, list->capacity);
    for (int i = 0; i < list->size; i++) {
        printf("\"%s\"", list->data[i]);
        if (i < list->size - 1) printf(", ");
    }
    printf("]\n");
}