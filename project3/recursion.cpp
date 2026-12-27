#include "recursion.h"
#include <cstdio>

// Computes n! recursively and counts function invocations.
// Parameters: n - non-negative integer; calls - optional pointer to call counter.
// Returns: factorial of n as unsigned long long (0 if n < 0).
unsigned long long factorial_rec(int n, long *calls) {
    if (calls != nullptr) {
        (*calls)++;
    }
    if (n < 0) {
        return 0ULL;
    }
    if (n == 0 || n == 1) {
        return 1ULL;
    }
    return static_cast<unsigned long long>(n) * factorial_rec(n - 1, calls);
}

// Computes the n-th Fibonacci number recursively and increments call counter.
// Parameters: n - non-negative index; calls - pointer to call counter (may be null).
// Returns: n-th Fibonacci number as unsigned long long.
unsigned long long fib_rec(int n, long *calls) {
    if (calls != nullptr) {
        (*calls)++;
    }
    if (n <= 0) {
        return 0ULL;
    }
    if (n == 1) {
        return 1ULL;
    }
    return fib_rec(n - 1, calls) + fib_rec(n - 2, calls);
}

// Computes the n-th Fibonacci number using memoization with a caller-supplied array.
// Parameters: n - non-negative index; memo - array of size >= n+1; calls - call counter pointer.
// Returns: n-th Fibonacci number as unsigned long long.
unsigned long long fib_memo_rec(int n, unsigned long long memo[], long *calls) {
    if (calls != nullptr) {
        (*calls)++;
    }
    if (n <= 0) {
        return 0ULL;
    }
    if (n == 1) {
        return 1ULL;
    }
    if (memo[n] != 0ULL) {
        return memo[n];
    }
    memo[n] = fib_memo_rec(n - 1, memo, calls) + fib_memo_rec(n - 2, memo, calls);
    return memo[n];
}

// Multiplies two non-negative integers recursively using repeated addition.
// Parameters: a - multiplicand; b - non-negative multiplier.
// Returns: product a * b as long long.
long long multiply_rec(long long a, int b) {
    if (b <= 0) {
        return 0LL;
    }
    return a + multiply_rec(a, b - 1);
}

// Computes base^exp recursively via fast exponentiation (exponentiation by squaring).
// Parameters: base - base value; exp - non-negative exponent.
// Returns: base raised to power exp as unsigned long long.
unsigned long long power_rec(unsigned long long base, unsigned int exp) {
    if (exp == 0U) {
        return 1ULL;
    }
    unsigned long long half = power_rec(base, exp / 2U);
    unsigned long long sq = half * half;
    if ((exp % 2U) == 1U) {
        return sq * base;
    }
    return sq;
}

// Computes greatest common divisor of two non-negative integers using Euclid's algorithm.
// Parameters: a - first non-negative integer; b - second non-negative integer.
// Returns: gcd(a, b) as unsigned long long.
unsigned long long gcd_rec(unsigned long long a, unsigned long long b) {
    if (b == 0ULL) {
        return a;
    }
    return gcd_rec(b, a % b);
}

// Searches for key in sorted array a[lo..hi] recursively using binary search.
// Parameters: a - sorted integer array; lo - lower index; hi - upper index; key - target value.
// Returns: index of key if found, otherwise -1.
int binary_search_rec(const int a[], int lo, int hi, int key) {
    if (lo > hi) {
        return -1;
    }
    int mid = lo + (hi - lo) / 2;
    if (a[mid] == key) {
        return mid;
    }
    if (a[mid] > key) {
        return binary_search_rec(a, lo, mid - 1, key);
    }
    return binary_search_rec(a, mid + 1, hi, key);
}

// Reverses character range s[lo..hi] in place recursively.
// Parameters: s - character array; lo - starting index; hi - ending index.
// Returns: nothing.
void reverse_rec(char s[], int lo, int hi) {
    if (lo >= hi) {
        return;
    }
    char tmp = s[lo];
    s[lo] = s[hi];
    s[hi] = tmp;
    reverse_rec(s, lo + 1, hi - 1);
}

// Solves Tower of Hanoi recursively and prints each disk move.
// Parameters: n - disk count; from - source peg; to - target peg; via - auxiliary peg.
// Returns: nothing.
void hanoi_rec(int n, char from, char to, char via) {
    if (n <= 0) {
        return;
    }
    if (n == 1) {
        std::printf("Move disk 1 from %c to %c\n", from, to);
        return;
    }
    hanoi_rec(n - 1, from, via, to);
    std::printf("Move disk %d from %c to %c\n", n, from, to);
    hanoi_rec(n - 1, via, to, from);
}
