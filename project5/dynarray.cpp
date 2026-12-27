#include "dynarray.h"
#include <cstdio>
#include <cstdlib>

// Initializes a dynamic integer array with the given initial capacity using malloc.
// Parameters: a - pointer to DynArray; capacity - initial number of int slots.
// Returns: nothing. Exits with message if allocation fails or capacity is invalid.
void da_init(DynArray *a, int capacity) {
    if (a == nullptr || capacity <= 0) {
        std::fprintf(stderr, "Error: invalid DynArray initialization parameters.\n");
        std::exit(1);
    }

    std::size_t bytes = static_cast<std::size_t>(capacity) * sizeof(int);
    int *buf = static_cast<int *>(std::malloc(bytes));
    if (buf == nullptr) {
        std::fprintf(stderr, "Error: malloc failed while initializing DynArray.\n");
        std::exit(1);
    }

    a->data = buf;
    a->size = 0;
    a->capacity = capacity;
    a->realloc_count = 0;
}

// Appends an integer value to the dynamic array, doubling capacity with realloc when full.
// Parameters: a - pointer to DynArray; value - integer element to append.
// Returns: nothing. Exits with message if realloc fails.
void da_push(DynArray *a, int value) {
    if (a == nullptr || a->data == nullptr) {
        std::fprintf(stderr, "Error: DynArray is not initialized.\n");
        std::exit(1);
    }

    if (a->size >= a->capacity) {
        int new_cap = a->capacity * 2;
        std::size_t new_bytes = static_cast<std::size_t>(new_cap) * sizeof(int);
        int *grown = static_cast<int *>(std::realloc(a->data, new_bytes));
        if (grown == nullptr) {
            std::fprintf(stderr, "Error: realloc failed while expanding DynArray.\n");
            std::free(a->data);
            a->data = nullptr;
            std::exit(1);
        }
        a->data = grown;
        a->capacity = new_cap;
        a->realloc_count++;
    }

    *(a->data + a->size) = value;
    a->size++;
}

// Retrieves element at index with bounds checking.
// Parameters: a - pointer to const DynArray; index - zero-based element index.
// Returns: element at index, or 0 after printing an error message if out of bounds.
int da_get(const DynArray *a, int index) {
    if (a == nullptr || a->data == nullptr) {
        std::fprintf(stderr, "Error: DynArray is null in da_get.\n");
        return 0;
    }
    if (index < 0 || index >= a->size) {
        std::fprintf(stderr, "Error: index %d out of bounds (size %d).\n", index, a->size);
        return 0;
    }
    return *(a->data + index);
}

// Prints elements in [begin, end) using pointer arithmetic without [] indexing.
// Parameters: begin - pointer to first element; end - one-past-the-end pointer.
// Returns: nothing.
void da_print(const int *begin, const int *end) {
    if (begin == nullptr || end == nullptr || begin >= end) {
        return;
    }
    for (const int *p = begin; p < end; p++) {
        if (p != begin) {
            std::printf(" ");
        }
        std::printf("%d", *p);
    }
}

// Reverses elements in [begin, end) in place using pointer arithmetic without [] indexing.
// Parameters: begin - pointer to first element; end - one-past-the-end pointer.
// Returns: nothing.
void da_reverse(int *begin, int *end) {
    if (begin == nullptr || end == nullptr || begin >= end) {
        return;
    }
    int *left = begin;
    int *right = end - 1;
    while (left < right) {
        swap(left, right);
        left++;
        right--;
    }
}

// Swaps two integers through pointers.
// Parameters: x - pointer to first integer; y - pointer to second integer.
// Returns: nothing.
void swap(int *x, int *y) {
    if (x == nullptr || y == nullptr) {
        return;
    }
    int tmp = *x;
    *x = *y;
    *y = tmp;
}

// Sorts array of length n using bubble sort and a comparator function pointer.
// Parameters: arr - pointer to array start; n - element count; cmp - comparison callback.
// Returns: nothing.
void da_bubble_sort(int *arr, int n, int (*cmp)(int, int)) {
    if (arr == nullptr || cmp == nullptr || n <= 1) {
        return;
    }
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - 1 - i; j++) {
            if (cmp(*(arr + j), *(arr + j + 1)) > 0) {
                swap(arr + j, arr + j + 1);
            }
        }
    }
}

// Sums n integers starting at arr using pointer arithmetic without [] indexing.
// Parameters: arr - pointer to first integer; n - number of elements.
// Returns: sum of elements as int.
int da_sum(const int *arr, int n) {
    if (arr == nullptr || n <= 0) {
        return 0;
    }
    int total = 0;
    const int *p = arr;
    const int *end = arr + n;
    while (p < end) {
        total += *p;
        p++;
    }
    return total;
}

// Searches for key among n elements starting at arr using pointer arithmetic without [] indexing.
// Parameters: arr - pointer to first integer; n - number of elements; key - value to find.
// Returns: pointer to matching element, or NULL if not found.
int *da_find(int *arr, int n, int key) {
    if (arr == nullptr || n <= 0) {
        return NULL;
    }
    int *p = arr;
    int *end = arr + n;
    while (p < end) {
        if (*p == key) {
            return p;
        }
        p++;
    }
    return NULL;
}

// Frees dynamically allocated buffer of DynArray and resets fields.
// Parameters: a - pointer to DynArray.
// Returns: nothing.
void da_free(DynArray *a) {
    if (a == nullptr) {
        return;
    }
    std::free(a->data);
    a->data = nullptr;
    a->size = 0;
    a->capacity = 0;
    a->realloc_count = 0;
}

// Prints address step size (p + 1) vs sizeof for int, double, and char arrays.
// Parameters: none.
// Returns: nothing.
void run_pointer_step_experiment(void) {
    int i_arr[3] = {10, 20, 30};
    double d_arr[3] = {1.5, 2.5, 3.5};
    char c_arr[3] = {'a', 'b', 'c'};

    const int *pi = i_arr;
    const double *pd = d_arr;
    const char *pc = c_arr;

    std::ptrdiff_t diff_i = reinterpret_cast<const char *>(pi + 1) - reinterpret_cast<const char *>(pi);
    std::ptrdiff_t diff_d = reinterpret_cast<const char *>(pd + 1) - reinterpret_cast<const char *>(pd);
    std::ptrdiff_t diff_c = reinterpret_cast<const char *>(pc + 1) - reinterpret_cast<const char *>(pc);

    std::printf("--- Pointer Step Experiment (p + 1 vs sizeof) ---\n");
    std::printf("int:    p=%p, p+1=%p | step=%td bytes | sizeof(int)=%zu\n",
                static_cast<const void *>(pi), static_cast<const void *>(pi + 1),
                diff_i, sizeof(int));
    std::printf("double: p=%p, p+1=%p | step=%td bytes | sizeof(double)=%zu\n",
                static_cast<const void *>(pd), static_cast<const void *>(pd + 1),
                diff_d, sizeof(double));
    std::printf("char:   p=%p, p+1=%p | step=%td bytes | sizeof(char)=%zu\n",
                static_cast<const void *>(pc), static_cast<const void *>(pc + 1),
                diff_c, sizeof(char));
}
