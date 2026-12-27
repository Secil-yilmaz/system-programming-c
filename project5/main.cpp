#include "dynarray.h"
#include <cstdio>
#include <cstdlib>

static const int INITIAL_CAPACITY = 8;

// Comparator for ascending sort.
// Parameters: a - first integer; b - second integer.
// Returns: positive if a > b, negative if a < b, 0 if equal.
static int cmp_asc(int a, int b) {
    if (a > b) return 1;
    if (a < b) return -1;
    return 0;
}

// Comparator for descending sort.
// Parameters: a - first integer; b - second integer.
// Returns: positive if a < b, negative if a > b, 0 if equal.
static int cmp_desc(int a, int b) {
    if (a < b) return 1;
    if (a > b) return -1;
    return 0;
}

// Runs library verification tests (pointer step, bounds, reverse, sort, sum, find).
// Parameters: none.
// Returns: nothing.
static void run_library_tests(void) {
    run_pointer_step_experiment();

    DynArray demo;
    da_init(&demo, INITIAL_CAPACITY);
    int sample_vals[6] = {42, 7, 19, 3, 88, 15};
    for (int i = 0; i < 6; i++) {
        da_push(&demo, *(sample_vals + i));
    }

    std::printf("\n--- DynArray Library Tests ---\n");
    std::printf("Elements: ");
    da_print(demo.data, demo.data + demo.size);
    std::printf("\n");

    std::printf("Sum: %d\n", da_sum(demo.data, demo.size));
    std::printf("Get index 2: %d\n", da_get(&demo, 2));
    std::printf("Get out-of-bounds index 99: ");
    (void)da_get(&demo, 99);

    int *found = da_find(demo.data, demo.size, 88);
    if (found != NULL) {
        std::printf("Found key 88 at offset %td (value %d)\n", found - demo.data, *found);
    }

    da_reverse(demo.data, demo.data + demo.size);
    std::printf("Reversed: ");
    da_print(demo.data, demo.data + demo.size);
    std::printf("\n");

    da_bubble_sort(demo.data, demo.size, cmp_asc);
    std::printf("Sorted ascending: ");
    da_print(demo.data, demo.data + demo.size);
    std::printf("\n");

    da_bubble_sort(demo.data, demo.size, cmp_desc);
    std::printf("Sorted descending: ");
    da_print(demo.data, demo.data + demo.size);
    std::printf("\n\n");

    da_free(&demo);
}

// Runs Sieve of Eratosthenes up to N and prints summary statistics.
// Parameters: argc - argument count; argv - argument vector.
// Returns: 0 on success, non-zero on invalid usage or allocation failure.
int main(int argc, char *argv[]) {
    if (argc < 2) {
        std::fprintf(stderr, "Usage: %s <N> [--test]\n", (argc > 0 && argv[0] != nullptr) ? argv[0] : "./primes");
        return 1;
    }

    long n_long = std::strtol(argv[1], nullptr, 10);
    if (n_long < 2L || n_long > 50000000L) {
        std::fprintf(stderr, "Error: N must be an integer between 2 and 50000000.\n");
        return 1;
    }
    int n = static_cast<int>(n_long);

    if (argc >= 3) {
        run_library_tests();
    }

    char *is_prime = nullptr;
    try {
        is_prime = new char[static_cast<std::size_t>(n) + 1U];
    } catch (...) {
        std::fprintf(stderr, "Error: failed to allocate sieve array of size %d.\n", n + 1);
        return 1;
    }

    for (int i = 0; i <= n; i++) {
        is_prime[i] = 1;
    }
    is_prime[0] = 0;
    is_prime[1] = 0;

    for (long p = 2L; p * p <= static_cast<long>(n); p++) {
        if (is_prime[p]) {
            for (long multiple = p * p; multiple <= static_cast<long>(n); multiple += p) {
                is_prime[multiple] = 0;
            }
        }
    }

    DynArray primes;
    da_init(&primes, INITIAL_CAPACITY);

    for (int i = 2; i <= n; i++) {
        if (is_prime[i]) {
            da_push(&primes, i);
        }
    }

    std::printf("Found %d primes between 2 and %d.\n", primes.size, n);

    int first_count = (primes.size < 10) ? primes.size : 10;
    std::printf("First %d: ", first_count);
    da_print(primes.data, primes.data + first_count);
    std::printf("\n");

    int last_count = (primes.size < 10) ? primes.size : 10;
    std::printf("Last %d: ", last_count);
    da_print(primes.data + (primes.size - last_count), primes.data + primes.size);
    std::printf("\n");

    std::printf("realloc calls: %d (initial capacity %d)\n", primes.realloc_count, INITIAL_CAPACITY);

    da_free(&primes);
    delete[] is_prime;
    is_prime = nullptr;

    return 0;
}
