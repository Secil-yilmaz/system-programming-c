#include "recursion.h"
#include "iterative.h"
#include <cstdio>
#include <cstring>
#include <ctime>

static const int FIB_MAX_N = 40;

// Demonstrates pass-by-value behavior (twice example): modifying a local copy does not change caller.
// Parameters: x - value passed by copy from caller.
// Returns: nothing.
static void twice_by_value(int x) {
    x = x * 2;
    std::printf("  Inside twice_by_value: local copy x = %d\n", x);
}

// Finds the smallest n >= 1 where n! overflows unsigned long long.
// Parameters: none.
// Returns: first n where factorial overflows unsigned long long.
static int find_factorial_overflow_n(void) {
    unsigned long long prev = 1ULL;
    for (int n = 2; n <= 100; ++n) {
        unsigned long long next = prev * static_cast<unsigned long long>(n);
        if (next / static_cast<unsigned long long>(n) != prev) {
            return n;
        }
        prev = next;
    }
    return -1;
}

// Runs function tests and prints Fibonacci call-count and runtime comparison tables.
// Parameters: none.
// Returns: 0 on success.
int main(void) {
    std::printf("=== 1. Pass-by-Value Test (twice example) ===\n");
    int val = 7;
    std::printf("  Before call: val = %d\n", val);
    twice_by_value(val);
    std::printf("  After call:  val = %d (unchanged)\n\n", val);

    std::printf("=== 2. Factorial & Overflow Check ===\n");
    if (factorial_rec(-3, nullptr) == 0ULL) {
        std::printf("  Error: factorial is not defined for negative input (-3).\n");
    }
    std::printf("  5! (rec / iter): %llu / %llu\n", factorial_rec(5, nullptr), factorial_iter(5));
    int overflow_n = find_factorial_overflow_n();
    std::printf("  unsigned long long factorial overflows at n = %d\n\n", overflow_n);

    std::printf("=== 3. Multiply, Power, GCD, Binary Search, Reverse ===\n");
    std::printf("  multiply(6, 4) rec / iter: %lld / %lld\n", multiply_rec(6LL, 4), multiply_iter(6LL, 4));
    std::printf("  power(2, 10) rec / iter:   %llu / %llu\n", power_rec(2ULL, 10U), power_iter(2ULL, 10U));
    std::printf("  gcd(48, 18) rec / iter:    %llu / %llu\n", gcd_rec(48ULL, 18ULL), gcd_iter(48ULL, 18ULL));

    const int sorted_arr[7] = {3, 8, 15, 23, 42, 56, 91};
    std::printf("  binarySearch(42) rec / iter: idx %d / idx %d\n",
                binary_search_rec(sorted_arr, 0, 6, 42),
                binary_search_iter(sorted_arr, 0, 6, 42));

    char s_rec[20];
    char s_iter[20];
    std::strcpy(s_rec, "recursion");
    std::strcpy(s_iter, "recursion");
    reverse_rec(s_rec, 0, static_cast<int>(std::strlen(s_rec)) - 1);
    reverse_iter(s_iter, 0, static_cast<int>(std::strlen(s_iter)) - 1);
    std::printf("  reverse(\"recursion\") rec / iter: %s / %s\n\n", s_rec, s_iter);

    std::printf("=== 4. Tower of Hanoi (n = 3) ===\n");
    std::printf("  Recursive:\n");
    hanoi_rec(3, 'A', 'C', 'B');
    std::printf("  Iterative:\n");
    hanoi_iter(3, 'A', 'C', 'B');
    std::printf("\n");

    std::printf("=== 5. Fibonacci Comparison (n = 10, 20, 30, 35) ===\n");
    std::printf("%-4s | %-12s | %-12s | %-12s | %-12s | %-12s\n",
                "n", "Rec Calls", "Rec Sec", "Iter Sec", "Memo Calls", "Memo Sec");
    std::printf("-----+--------------+--------------+--------------+--------------+--------------\n");

    const int ns[4] = {10, 20, 30, 35};
    for (int idx = 0; idx < 4; ++idx) {
        int n = ns[idx];
        long rec_calls = 0L;
        long memo_calls = 0L;
        unsigned long long memo[FIB_MAX_N + 1];
        for (int m = 0; m <= FIB_MAX_N; ++m) {
            memo[m] = 0ULL;
        }

        std::clock_t t0 = std::clock();
        unsigned long long r_val = fib_rec(n, &rec_calls);
        std::clock_t t1 = std::clock();

        std::clock_t t2 = std::clock();
        unsigned long long i_val = fib_iter(n);
        std::clock_t t3 = std::clock();

        std::clock_t t4 = std::clock();
        unsigned long long m_val = fib_memo_rec(n, memo, &memo_calls);
        std::clock_t t5 = std::clock();

        double rec_sec = static_cast<double>(t1 - t0) / static_cast<double>(CLOCKS_PER_SEC);
        double iter_sec = static_cast<double>(t3 - t2) / static_cast<double>(CLOCKS_PER_SEC);
        double memo_sec = static_cast<double>(t5 - t4) / static_cast<double>(CLOCKS_PER_SEC);

        std::printf("%-4d | %-12ld | %-12.6f | %-12.6f | %-12ld | %-12.6f\n",
                    n, rec_calls, rec_sec, iter_sec, memo_calls, memo_sec);
        (void)r_val;
        (void)i_val;
        (void)m_val;
    }

    return 0;
}
