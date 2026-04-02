#ifndef DYNAMIC_LINKED_LIST
#define DYNAMIC_LINKED_LIST
#include <stdlib.h>
#include <stdio.h>

#define DEFINE_NODE(type) \
typedef struct Node_##type { \
    type value; \
    struct Node_##type* next; \
} Node_##type;

#define DEFINE_LIST(type) \
typedef struct List_##type { \
    Node_##type* head; \
    Node_##type* tail; \
    int size; \
} List_##type;

#define DEFINE_APPEND_IMPL(type) \
void append_##type##_impl(List_##type* list, type value) { \
    Node_##type* new_node = malloc(sizeof(Node_##type)); \
    if (!new_node) { \
        printf("Node not created. Returning with no action\n"); \
        return; \
    } \
    new_node->value = value; \
    new_node->next = NULL; \
    if (list->head == NULL) { \
        list->head = new_node; \
        list->tail = new_node; \
    } else { \
        list->tail->next = new_node; \
        list->tail = new_node; \
    } \
    list->size++; \
}

#define DEFINE_INSERT_IMPL(type) \
void insert_##type##_impl(List_##type* list, int index, type value) { \
    if (index < 0 || index > list->size) { \
        printf("Invalid index %d for list of size %d\n", index, list->size); \
        return; \
    } \
    \
    Node_##type* new_node = malloc(sizeof(Node_##type)); \
    if (!new_node) { \
        printf("Node not created. Returning with no action\n"); \
        return; \
    } \
    new_node->value = value; \
    \
    /* Insert at beginning (index 0) */ \
    if (index == 0) { \
        new_node->next = list->head; \
        list->head = new_node; \
        if (list->tail == NULL) { \
            list->tail = new_node; \
        } \
    } \
    /* Insert at end */ \
    else if (index == list->size) { \
        new_node->next = NULL; \
        if (list->tail) { \
            list->tail->next = new_node; \
        } \
        list->tail = new_node; \
    } \
    /* Insert in middle */ \
    else { \
        Node_##type* current = list->head; \
        for (int i = 0; i < index - 1; i++) { \
            current = current->next; \
        } \
        new_node->next = current->next; \
        current->next = new_node; \
    } \
    \
    list->size++; \
}

#define DEFINE_POP_IMPL(type) \
void pop_##type##_impl(List_##type* list, int index) { \
    if (list->size == 0) { \
        printf("Cannot pop from empty list\n"); \
        return; \
    } \
    \
    if (index < 0 || index >= list->size) { \
        printf("Invalid index %d for list of size %d\n", index, list->size); \
        return; \
    } \
    \
    Node_##type* to_remove; \
    \
    /* Popping the first element (index 0) */ \
    if (index == 0) { \
        to_remove = list->head; \
        list->head = list->head->next; \
        \
        /* If this was the last element, reset tail */ \
        if (list->size == 1) { \
            list->tail = NULL; \
        } \
    } \
    /* Popping from middle or end */ \
    else { \
        Node_##type* current = list->head; \
        for (int i = 0; i < index - 1; i++) { \
            current = current->next; \
        } \
        to_remove = current->next; \
        current->next = to_remove->next; \
        \
        /* If we removed the last element, update tail */ \
        if (index == list->size - 1) { \
            list->tail = current; \
        } \
    } \
    \
    free(to_remove); \
    list->size--; \
}

#define DEFINE_LIST_ESSENTIALS(type) \
    DEFINE_NODE(type) \
    DEFINE_LIST(type) \
    DEFINE_APPEND_IMPL(type) \
    DEFINE_INSERT_IMPL(type) \
    DEFINE_POP_IMPL(type)

#define List(type) List_##type
#define Node(type) Node_##type

// Generic dispatch macros - part of the library API
#define append(list, value) _Generic((list), \
    List_int*: append_int_impl, \
    List_float*: append_float_impl, \
    List_string*: append_string_impl, \
    default: (void)0 \
)(list, value)

#define insert(list, index, value) _Generic((list), \
    List_int*: insert_int_impl, \
    List_float*: insert_float_impl, \
    List_string*: insert_string_impl, \
    default: (void)0 \
)(list, index, value)

#define pop(list, index) _Generic((list), \
    List_int*: pop_int_impl, \
    List_float*: pop_float_impl, \
    List_string*: pop_string_impl, \
    default: (void)0 \
)(list, index)

#define create_list(name, type) \
    List(type)* name = malloc(sizeof(List(type))); \
    if (name) { \
        name->head = NULL; \
        name->tail = NULL; \
        name->size = 0; \
    }

#endif
