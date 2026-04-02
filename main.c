#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "linked-list.h"

// User-defined string type (example of how our system works with custom types)
typedef struct string {
    char* data;
    size_t length;
} string;

// Helper functions for our custom string type
string create_string(const char* str) {
    string s;
    s.length = strlen(str);
    s.data = malloc(s.length + 1);
    if (s.data) {
        strcpy(s.data, str);
    }
    return s;
}

void print_string(string s) {
    if (s.data) {
        printf("\"%s\"", s.data);
    } else {
        printf("(null)");
    }
}

// Define all the list essentials for the types we'll use
DEFINE_LIST_ESSENTIALS(int)
DEFINE_LIST_ESSENTIALS(float)
DEFINE_LIST_ESSENTIALS(string)

// Print functions for each type
void print_int_list(List(int)* list) {
    printf("Int List (size: %d): ", list->size);
    Node(int)* current = list->head;
    while (current) {
        printf("%d -> ", current->value);
        current = current->next;
    }
    printf("NULL\n");
}

void print_float_list(List(float)* list) {
    printf("Float List (size: %d): ", list->size);
    Node(float)* current = list->head;
    while (current) {
        printf("%.2f -> ", current->value);
        current = current->next;
    }
    printf("NULL\n");
}

void print_string_list(List(string)* list) {
    printf("String List (size: %d): ", list->size);
    Node(string)* current = list->head;
    while (current) {
        print_string(current->value);
        printf(" -> ");
        current = current->next;
    }
    printf("NULL\n");
}

int main(void) {
    printf("=== Testing Templated Linked Lists ===\n");
    printf("Demonstrating lists with built-in types (int, float) and user-defined types (string)\n\n");

    // Create three different typed lists
    create_list(int_list, int);
    create_list(float_list, float);
    create_list(string_list, string);

    if (!int_list || !float_list || !string_list) {
        printf("Failed to create lists!\n");
        return EXIT_FAILURE;
    }

    printf("Created three typed lists successfully!\n\n");

    // Add 3 elements to int list
    printf("Adding elements to int list...\n");
    append(int_list, 42);
    append(int_list, 100);
    append(int_list, 255);
    print_int_list(int_list);

    // Add 3 elements to float list  
    printf("\nAdding elements to float list...\n");
    append(float_list, 3.14f);
    append(float_list, 2.71f);
    append(float_list, 1.41f);
    print_float_list(float_list);

    // Add 3 elements to string list
    printf("\nAdding elements to string list...\n");
    append(string_list, create_string("Hello"));
    append(string_list, create_string("World"));
    append(string_list, create_string("C Templates"));
    print_string_list(string_list);

    printf("\n=== Lists after initial appends ===\n");
    print_int_list(int_list);
    print_float_list(float_list);
    print_string_list(string_list);

    printf("\n=== Testing Insert Functionality ===\n");

    // Insert 2 elements in int list
    printf("\nInserting 2 elements in int list...\n");
    insert(int_list, 0, 999);        // Insert at beginning
    insert(int_list, 2, 777);        // Insert in middle
    printf("After inserts: ");
    print_int_list(int_list);

    // Insert 2 elements in float list
    printf("\nInserting 2 elements in float list...\n");
    insert(float_list, 1, 99.99f);   // Insert in early position
    insert(float_list, float_list->size, 88.88f); // Insert at end
    printf("After inserts: ");
    print_float_list(float_list);

    // Insert 2 elements in string list
    printf("\nInserting 2 elements in string list...\n");
    insert(string_list, 0, create_string("Start"));  // Insert at beginning
    insert(string_list, 3, create_string("Middle")); // Insert in middle
    printf("After inserts: ");
    print_string_list(string_list);

    printf("\n=== Final state of all lists ===\n");
    print_int_list(int_list);
    print_float_list(float_list);
    print_string_list(string_list);

    printf("\n=== Testing Pop Functionality ===\n");

    // Test popping from different positions
    printf("\n1. Pop from beginning of int list (index 0):\n");
    printf("Before: ");
    print_int_list(int_list);
    pop(int_list, 0);
    printf("After:  ");
    print_int_list(int_list);

    printf("\n2. Pop from middle of float list (index 2):\n");
    printf("Before: ");
    print_float_list(float_list);
    pop(float_list, 2);
    printf("After:  ");
    print_float_list(float_list);

    printf("\n3. Pop from end of string list (last index):\n");
    printf("Before: ");
    print_string_list(string_list);
    pop(string_list, string_list->size - 1);
    printf("After:  ");
    print_string_list(string_list);

    // Test edge cases
    printf("\n=== Testing Pop Edge Cases ===\n");
    
    printf("\n4. Pop all remaining elements from int list:\n");
    while (int_list->size > 0) {
        printf("Before: ");
        print_int_list(int_list);
        pop(int_list, 0);  // Always pop first element
        printf("After:  ");
        print_int_list(int_list);
    }

    printf("\n5. Try to pop from empty list:\n");
    pop(int_list, 0);

    printf("\n6. Try to pop with invalid indices:\n");
    printf("Attempting to pop index -1 from float list:\n");
    pop(float_list, -1);
    
    printf("Attempting to pop index 100 from float list:\n");
    pop(float_list, 100);

    printf("\n=== Final state after all pops ===\n");
    print_int_list(int_list);
    print_float_list(float_list);
    print_string_list(string_list);

    printf("\n=== All lists created and populated successfully! ===\n");

    // Clean up string memory before freeing lists
    Node(string)* current = string_list->head;
    while (current) {
        if (current->value.data) {
            free(current->value.data);
        }
        current = current->next;
    }

    // Note: In a complete implementation, we'd need cleanup functions 
    // to properly free all nodes in each list. For this demo, we're 
    // just freeing the list structures.
    free(int_list);
    free(float_list);
    free(string_list);

    return EXIT_SUCCESS;
}
