#include "../headers/linked-list.h"
#include <string.h>

// ============== INTEGER LINKEDLIST IMPLEMENTATION ==============

List_int* create_linkedlist_int() {
    List_int* list = malloc(sizeof(List_int));
    if (!list) {
        printf("LinkedList not created. Memory allocation failed\n");
        return NULL;
    }
    
    list->head = NULL;
    list->tail = NULL;
    list->size = 0;
    return list;
}

void destroy_linkedlist_int(List_int* list) {
    if (!list) return;
    
    Node_int* current = list->head;
    while (current) {
        Node_int* next = current->next;
        free(current);
        current = next;
    }
    free(list);
}

void linked_list_i_append(List_int* list, int value) {
    if (!list) {
        printf("Invalid linkedlist provided\n");
        return;
    }
    
    Node_int* new_node = malloc(sizeof(Node_int));
    if (!new_node) {
        printf("Node not created. Returning with no action\n");
        return;
    }
    
    new_node->value = value;
    new_node->next = NULL;
    
    if (list->head == NULL) {
        list->head = new_node;
        list->tail = new_node;
    } else {
        list->tail->next = new_node;
        list->tail = new_node;
    }
    list->size++;
}

void linked_list_i_insert(List_int* list, int index, int value) {
    if (!list) {
        printf("Invalid linkedlist provided\n");
        return;
    }
    
    if (index < 0 || index > list->size) {
        printf("Invalid index %d for linkedlist of size %d\n", index, list->size);
        return;
    }
    
    Node_int* new_node = malloc(sizeof(Node_int));
    if (!new_node) {
        printf("Node not created. Returning with no action\n");
        return;
    }
    new_node->value = value;
    
    // Insert at beginning (index 0)
    if (index == 0) {
        new_node->next = list->head;
        list->head = new_node;
        if (list->tail == NULL) {
            list->tail = new_node;
        }
    }
    // Insert at end
    else if (index == list->size) {
        new_node->next = NULL;
        if (list->tail) {
            list->tail->next = new_node;
        }
        list->tail = new_node;
    }
    // Insert in middle
    else {
        Node_int* current = list->head;
        for (int i = 0; i < index - 1; i++) {
            current = current->next;
        }
        new_node->next = current->next;
        current->next = new_node;
    }
    
    list->size++;
}

void linked_list_i_pop(List_int* list, int index) {
    if (!list) {
        printf("Invalid linkedlist provided\n");
        return;
    }
    
    if (list->size == 0) {
        printf("Cannot pop from empty linkedlist\n");
        return;
    }
    
    if (index < 0 || index >= list->size) {
        printf("Invalid index %d for linkedlist of size %d\n", index, list->size);
        return;
    }
    
    Node_int* to_remove;
    
    // Popping the first element (index 0)
    if (index == 0) {
        to_remove = list->head;
        list->head = list->head->next;
        
        // If this was the last element, reset tail
        if (list->size == 1) {
            list->tail = NULL;
        }
    }
    // Popping from middle or end
    else {
        Node_int* current = list->head;
        for (int i = 0; i < index - 1; i++) {
            current = current->next;
        }
        to_remove = current->next;
        current->next = to_remove->next;
        
        // If we removed the last element, update tail
        if (index == list->size - 1) {
            list->tail = current;
        }
    }
    
    free(to_remove);
    list->size--;
}

int linked_list_i_get(List_int* list, int index) {
    if (!list || index < 0 || index >= list->size) {
        printf("Invalid index or linkedlist\n");
        return 0; // Default value
    }
    
    Node_int* current = list->head;
    for (int i = 0; i < index; i++) {
        current = current->next;
    }
    return current->value;
}

void print_linkedlist_int(List_int* list) {
    if (!list) {
        printf("LinkedList is NULL\n");
        return;
    }
    
    printf("LinkedList_int [size: %d]: ", list->size);
    Node_int* current = list->head;
    while (current) {
        printf("%d", current->value);
        if (current->next) printf(" -> ");
        current = current->next;
    }
    printf(" -> NULL\n");
}

// ============== FLOAT LINKEDLIST IMPLEMENTATION ==============

List_float* create_linkedlist_float() {
    List_float* list = malloc(sizeof(List_float));
    if (!list) {
        printf("LinkedList not created. Memory allocation failed\n");
        return NULL;
    }
    
    list->head = NULL;
    list->tail = NULL;
    list->size = 0;
    return list;
}

void destroy_linkedlist_float(List_float* list) {
    if (!list) return;
    
    Node_float* current = list->head;
    while (current) {
        Node_float* next = current->next;
        free(current);
        current = next;
    }
    free(list);
}

void linked_list_f_append(List_float* list, float value) {
    if (!list) {
        printf("Invalid linkedlist provided\n");
        return;
    }
    
    Node_float* new_node = malloc(sizeof(Node_float));
    if (!new_node) {
        printf("Node not created. Returning with no action\n");
        return;
    }
    
    new_node->value = value;
    new_node->next = NULL;
    
    if (list->head == NULL) {
        list->head = new_node;
        list->tail = new_node;
    } else {
        list->tail->next = new_node;
        list->tail = new_node;
    }
    list->size++;
}

void linked_list_f_insert(List_float* list, int index, float value) {
    if (!list) {
        printf("Invalid linkedlist provided\n");
        return;
    }
    
    if (index < 0 || index > list->size) {
        printf("Invalid index %d for linkedlist of size %d\n", index, list->size);
        return;
    }
    
    Node_float* new_node = malloc(sizeof(Node_float));
    if (!new_node) {
        printf("Node not created. Returning with no action\n");
        return;
    }
    new_node->value = value;
    
    // Insert at beginning (index 0)
    if (index == 0) {
        new_node->next = list->head;
        list->head = new_node;
        if (list->tail == NULL) {
            list->tail = new_node;
        }
    }
    // Insert at end
    else if (index == list->size) {
        new_node->next = NULL;
        if (list->tail) {
            list->tail->next = new_node;
        }
        list->tail = new_node;
    }
    // Insert in middle
    else {
        Node_float* current = list->head;
        for (int i = 0; i < index - 1; i++) {
            current = current->next;
        }
        new_node->next = current->next;
        current->next = new_node;
    }
    
    list->size++;
}

void linked_list_f_pop(List_float* list, int index) {
    if (!list) {
        printf("Invalid linkedlist provided\n");
        return;
    }
    
    if (list->size == 0) {
        printf("Cannot pop from empty linkedlist\n");
        return;
    }
    
    if (index < 0 || index >= list->size) {
        printf("Invalid index %d for linkedlist of size %d\n", index, list->size);
        return;
    }
    
    Node_float* to_remove;
    
    // Popping the first element (index 0)
    if (index == 0) {
        to_remove = list->head;
        list->head = list->head->next;
        
        // If this was the last element, reset tail
        if (list->size == 1) {
            list->tail = NULL;
        }
    }
    // Popping from middle or end
    else {
        Node_float* current = list->head;
        for (int i = 0; i < index - 1; i++) {
            current = current->next;
        }
        to_remove = current->next;
        current->next = to_remove->next;
        
        // If we removed the last element, update tail
        if (index == list->size - 1) {
            list->tail = current;
        }
    }
    
    free(to_remove);
    list->size--;
}

float linked_list_f_get(List_float* list, int index) {
    if (!list || index < 0 || index >= list->size) {
        printf("Invalid index or linkedlist\n");
        return 0.0f; // Default value
    }
    
    Node_float* current = list->head;
    for (int i = 0; i < index; i++) {
        current = current->next;
    }
    return current->value;
}

void print_linkedlist_float(List_float* list) {
    if (!list) {
        printf("LinkedList is NULL\n");
        return;
    }
    
    printf("LinkedList_float [size: %d]: ", list->size);
    Node_float* current = list->head;
    while (current) {
        printf("%.2f", current->value);
        if (current->next) printf(" -> ");
        current = current->next;
    }
    printf(" -> NULL\n");
}

// ============== STRING LINKEDLIST IMPLEMENTATION ==============

List_string* create_linkedlist_string() {
    List_string* list = malloc(sizeof(List_string));
    if (!list) {
        printf("LinkedList not created. Memory allocation failed\n");
        return NULL;
    }
    
    list->head = NULL;
    list->tail = NULL;
    list->size = 0;
    return list;
}

void destroy_linkedlist_string(List_string* list) {
    if (!list) return;
    
    Node_string* current = list->head;
    while (current) {
        Node_string* next = current->next;
        // Free the string data
        free(current->value);
        free(current);
        current = next;
    }
    free(list);
}

void linked_list_s_append(List_string* list, const char* value) {
    if (!list) {
        printf("Invalid linkedlist provided\n");
        return;
    }
    
    Node_string* new_node = malloc(sizeof(Node_string));
    if (!new_node) {
        printf("Node not created. Returning with no action\n");
        return;
    }
    
    // Allocate memory for the string copy
    new_node->value = malloc((strlen(value) + 1) * sizeof(char));
    if (!new_node->value) {
        printf("String allocation failed\n");
        free(new_node);
        return;
    }
    
    strcpy(new_node->value, value);
    new_node->next = NULL;
    
    if (list->head == NULL) {
        list->head = new_node;
        list->tail = new_node;
    } else {
        list->tail->next = new_node;
        list->tail = new_node;
    }
    list->size++;
}

void linked_list_s_insert(List_string* list, int index, const char* value) {
    if (!list) {
        printf("Invalid linkedlist provided\n");
        return;
    }
    
    if (index < 0 || index > list->size) {
        printf("Invalid index %d for linkedlist of size %d\n", index, list->size);
        return;
    }
    
    Node_string* new_node = malloc(sizeof(Node_string));
    if (!new_node) {
        printf("Node not created. Returning with no action\n");
        return;
    }
    
    // Allocate memory for the string copy
    new_node->value = malloc((strlen(value) + 1) * sizeof(char));
    if (!new_node->value) {
        printf("String allocation failed\n");
        free(new_node);
        return;
    }
    
    strcpy(new_node->value, value);
    
    // Insert at beginning (index 0)
    if (index == 0) {
        new_node->next = list->head;
        list->head = new_node;
        if (list->tail == NULL) {
            list->tail = new_node;
        }
    }
    // Insert at end
    else if (index == list->size) {
        new_node->next = NULL;
        if (list->tail) {
            list->tail->next = new_node;
        }
        list->tail = new_node;
    }
    // Insert in middle
    else {
        Node_string* current = list->head;
        for (int i = 0; i < index - 1; i++) {
            current = current->next;
        }
        new_node->next = current->next;
        current->next = new_node;
    }
    
    list->size++;
}

void linked_list_s_pop(List_string* list, int index) {
    if (!list) {
        printf("Invalid linkedlist provided\n");
        return;
    }
    
    if (list->size == 0) {
        printf("Cannot pop from empty linkedlist\n");
        return;
    }
    
    if (index < 0 || index >= list->size) {
        printf("Invalid index %d for linkedlist of size %d\n", index, list->size);
        return;
    }
    
    Node_string* to_remove;
    
    // Popping the first element (index 0)
    if (index == 0) {
        to_remove = list->head;
        list->head = list->head->next;
        
        // If this was the last element, reset tail
        if (list->size == 1) {
            list->tail = NULL;
        }
    }
    // Popping from middle or end
    else {
        Node_string* current = list->head;
        for (int i = 0; i < index - 1; i++) {
            current = current->next;
        }
        to_remove = current->next;
        current->next = to_remove->next;
        
        // If we removed the last element, update tail
        if (index == list->size - 1) {
            list->tail = current;
        }
    }
    
    // Free the string data
    free(to_remove->value);
    free(to_remove);
    list->size--;
}

char* linked_list_s_get(List_string* list, int index) {
    if (!list || index < 0 || index >= list->size) {
        printf("Invalid index or linkedlist\n");
        return NULL;
    }
    
    Node_string* current = list->head;
    for (int i = 0; i < index; i++) {
        current = current->next;
    }
    return current->value;
}

void print_linkedlist_string(List_string* list) {
    if (!list) {
        printf("LinkedList is NULL\n");
        return;
    }
    
    printf("LinkedList_string [size: %d]: ", list->size);
    Node_string* current = list->head;
    while (current) {
        if (current->value) {
            printf("\"%s\"", current->value);
        } else {
            printf("(null)");
        }
        if (current->next) printf(" -> ");
        current = current->next;
    }
    printf(" -> NULL\n");
}