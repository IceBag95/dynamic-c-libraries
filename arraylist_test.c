#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "src/headers/arraylist.h"

void test_int_arraylist() {
    printf("=== Testing Integer ArrayList ===\n");
    
    // Create arraylist
    ArrayList_int* list = create_arraylist_int();
    if (!list) {
        printf("Failed to create int arraylist\n");
        return;
    }
    
    printf("1. Testing append operations:\n");
    // Test append (add) operations
    for (int i = 1; i <= 15; i++) {
        array_list_i_append(list, i * 10);
    }
    print_arraylist_int(list);
    
    printf("\n2. Testing insert operations:\n");
    // Test insert operations
    array_list_i_insert(list, 0, 5);  // Insert at beginning
    print_arraylist_int(list);
    
    array_list_i_insert(list, 8, 85);  // Insert in middle
    print_arraylist_int(list);
    
    array_list_i_insert(list, list->size, 999);  // Insert at end
    print_arraylist_int(list);
    
    // Test invalid insert
    array_list_i_insert(list, -1, 100);  // Should fail
    array_list_i_insert(list, list->size + 5, 100);  // Should fail
    
    printf("\n3. Testing pop operations:\n");
    // Test valid pop operations
    printf("Before pop operations: ");
    print_arraylist_int(list);
    
    array_list_i_pop(list, 1);  // Pop second element
    printf("After popping index 1: ");
    print_arraylist_int(list);
    
    array_list_i_pop(list, list->size - 1);  // Pop last element
    printf("After popping last element: ");
    print_arraylist_int(list);
    
    // Test invalid pop operations
    printf("\n4. Testing restricted pop operations:\n");
    array_list_i_pop(list, 0);  // Should fail - cannot pop first element
    array_list_i_pop(list, -1);  // Should fail - invalid index
    array_list_i_pop(list, list->size);  // Should fail - index out of bounds
    
    printf("\n5. Testing get operation:\n");
    printf("Element at index 5: %d\n", array_list_i_get(list, 5));
    printf("Element at invalid index: %d\n", array_list_i_get(list, 100));
    
    // Cleanup
    destroy_arraylist_int(list);
    printf("Integer arraylist test completed.\n\n");
}

void test_float_arraylist() {
    printf("=== Testing Float ArrayList ===\n");
    
    // Create arraylist
    ArrayList_float* list = create_arraylist_float();
    if (!list) {
        printf("Failed to create float arraylist\n");
        return;
    }
    
    printf("1. Testing append operations:\n");
    // Test append operations with float values
    float values[] = {1.1f, 2.5f, 3.14f, 4.7f, 5.9f, 6.2f, 7.8f, 8.3f, 9.6f, 10.4f, 11.1f, 12.9f};
    for (int i = 0; i < 12; i++) {
        array_list_f_append(list, values[i]);
    }
    print_arraylist_float(list);
    
    printf("\n2. Testing insert operations:\n");
    // Test insert operations
    array_list_f_insert(list, 0, 0.5f);  // Insert at beginning
    print_arraylist_float(list);
    
    array_list_f_insert(list, 5, 99.99f);  // Insert in middle
    print_arraylist_float(list);
    
    printf("\n3. Testing pop operations:\n");
    printf("Before pop operations: ");
    print_arraylist_float(list);
    
    array_list_f_pop(list, 2);  // Pop third element
    printf("After popping index 2: ");
    print_arraylist_float(list);
    
    // Test invalid pop operations
    printf("\n4. Testing restricted pop operations:\n");
    array_list_f_pop(list, 0);  // Should fail - cannot pop first element
    
    printf("\n5. Testing get operation:\n");
    printf("Element at index 3: %.2f\n", array_list_f_get(list, 3));
    
    // Cleanup
    destroy_arraylist_float(list);
    printf("Float arraylist test completed.\n\n");
}

void test_string_arraylist() {
    printf("=== Testing String ArrayList ===\n");
    
    // Create arraylist
    ArrayList_string* list = create_arraylist_string();
    if (!list) {
        printf("Failed to create string arraylist\n");
        return;
    }
    
    printf("1. Testing append operations:\n");
    // Test append operations with strings
    const char* words[] = {"apple", "banana", "cherry", "date", "elderberry", "fig", "grape", "honeydew", "kiwi", "lemon", "mango", "orange"};
    for (int i = 0; i < 12; i++) {
        array_list_s_append(list, words[i]);
    }
    print_arraylist_string(list);
    
    printf("\n2. Testing insert operations:\n");
    // Test insert operations
    array_list_s_insert(list, 0, "avocado");  // Insert at beginning
    print_arraylist_string(list);
    
    array_list_s_insert(list, 7, "blueberry");  // Insert in middle
    print_arraylist_string(list);
    
    array_list_s_insert(list, list->size, "zucchini");  // Insert at end
    print_arraylist_string(list);
    
    printf("\n3. Testing pop operations:\n");
    printf("Before pop operations: ");
    print_arraylist_string(list);
    
    array_list_s_pop(list, 3);  // Pop fourth element
    printf("After popping index 3: ");
    print_arraylist_string(list);
    
    array_list_s_pop(list, list->size - 1);  // Pop last element
    printf("After popping last element: ");
    print_arraylist_string(list);
    
    // Test invalid pop operations
    printf("\n4. Testing restricted pop operations:\n");
    array_list_s_pop(list, 0);  // Should fail - cannot pop first element
    
    printf("\n5. Testing get operation:\n");
    char* element = array_list_s_get(list, 4);
    if (element) {
        printf("Element at index 4: %s\n", element);
    }
    
    // Test edge cases
    printf("\n6. Testing edge cases:\n");
    array_list_s_insert(list, -1, "invalid");  // Should fail
    array_list_s_pop(list, 100);  // Should fail
    
    // Cleanup
    destroy_arraylist_string(list);
    printf("String arraylist test completed.\n\n");
}

void test_dynamic_resizing() {
    printf("=== Testing Dynamic Resizing ===\n");
    
    ArrayList_int* list = create_arraylist_int();
    if (!list) {
        printf("Failed to create int arraylist for resizing test\n");
        return;
    }
    
    printf("Initial capacity: %d\n", list->capacity);
    
    // Add elements beyond initial capacity to trigger resizing
    printf("Adding 25 elements to trigger multiple resizes...\n");
    for (int i = 1; i <= 25; i++) {
        array_list_i_append(list, i);
        if (i == 10 || i == 20 || i == 25) {
            printf("After adding %d elements - Size: %d, Capacity: %d\n", i, list->size, list->capacity);
        }
    }
    
    print_arraylist_int(list);
    
    destroy_arraylist_int(list);
    printf("Dynamic resizing test completed.\n\n");
}

int main() {
    printf("ArrayList Implementation Test Suite\n");
    printf("===================================\n\n");
    
    test_int_arraylist();
    test_float_arraylist();
    test_string_arraylist();
    test_dynamic_resizing();
    
    printf("All tests completed!\n");
    return 0;
}