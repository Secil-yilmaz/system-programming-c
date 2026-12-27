#ifndef DYNARRAY_H
#define DYNARRAY_H

#include <cstddef>

typedef struct {
    int *data;
    int size;
    int capacity;
    int realloc_count;
} DynArray;

// Initializes a dynamic integer array with the given initial capacity using malloc.
// Parameters: a - pointer to DynArray; capacity - initial number of int slots.
// Returns: nothing. Exits with message if allocation fails or capacity is invalid.
void da_init(DynArray *a, int capacity);

// Appends an integer value to the dynamic array, doubling capacity with realloc when full.
// Parameters: a - pointer to DynArray; value - integer element to append.
// Returns: nothing. Exits with message if realloc fails.
void da_push(DynArray *a, int value);

// Retrieves element at index with bounds checking.
// Parameters: a - pointer to const DynArray; index - zero-based element index.
// Returns: element at index, or 0 after printing an error message if out of bounds.
int da_get(const DynArray *a, int index);

// Prints elements in [begin, end) using pointer arithmetic without [] indexing.
// Parameters: begin - pointer to first element; end - one-past-the-end pointer.
// Returns: nothing.
void da_print(const int *begin, const int *end);

// Reverses elements in [begin, end) in place using pointer arithmetic without [] indexing.
// Parameters: begin - pointer to first element; end - one-past-the-end pointer.
// Returns: nothing.
void da_reverse(int *begin, int *end);

// Swaps two integers through pointers.
// Parameters: x - pointer to first integer; y - pointer to second integer.
// Returns: nothing.
void swap(int *x, int *y);

// Sorts array of length n using bubble sort and a comparator function pointer.
// Parameters: arr - pointer to array start; n - element count; cmp - comparison callback.
// Returns: nothing.
void da_bubble_sort(int *arr, int n, int (*cmp)(int, int));

// Sums n integers starting at arr using pointer arithmetic without [] indexing.
// Parameters: arr - pointer to first integer; n - number of elements.
// Returns: sum of elements as int.
int da_sum(const int *arr, int n);

// Searches for key among n elements starting at arr using pointer arithmetic without [] indexing.
// Parameters: arr - pointer to first integer; n - number of elements; key - value to find.
// Returns: pointer to matching element, or NULL if not found.
int *da_find(int *arr, int n, int key);

// Frees dynamically allocated buffer of DynArray and resets fields.
// Parameters: a - pointer to DynArray.
// Returns: nothing.
void da_free(DynArray *a);

// Prints address step size (p + 1) vs sizeof for int, double, and char arrays.
// Parameters: none.
// Returns: nothing.
void run_pointer_step_experiment(void);

#endif
