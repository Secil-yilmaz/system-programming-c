#include "iterative.h"
#include <cstdio>

unsigned long long factorial_iter(int n) {
    if (n < 0) {
        return 0ULL;
    }
    unsigned long long res = 1ULL;
    for (int i = 2; i <= n; ++i) {
        res *= static_cast<unsigned long long>(i);
    }
    return res;
}

unsigned long long fib_iter(int n) {
    if (n <= 0) {
        return 0ULL;
    }
    if (n == 1) {
        return 1ULL;
    }
    unsigned long long prev2 = 0ULL;
    unsigned long long prev1 = 1ULL;
    for (int i = 2; i <= n; ++i) {
        unsigned long long curr = prev1 + prev2;
        prev2 = prev1;
        prev1 = curr;
    }
    return prev1;
}

long long multiply_iter(long long a, int b) {
    long long total = 0LL;
    for (int i = 0; i < b; ++i) {
        total += a;
    }
    return total;
}

unsigned long long power_iter(unsigned long long base, unsigned int exp) {
    unsigned long long result = 1ULL;
    unsigned long long cur_base = base;
    unsigned int cur_exp = exp;
    while (cur_exp > 0U) {
        if ((cur_exp % 2U) == 1U) {
            result *= cur_base;
        }
        cur_exp /= 2U;
        if (cur_exp > 0U) {
            cur_base *= cur_base;
        }
    }
    return result;
}

unsigned long long gcd_iter(unsigned long long a, unsigned long long b) {
    while (b != 0ULL) {
        unsigned long long rem = a % b;
        a = b;
        b = rem;
    }
    return a;
}

int binary_search_iter(const int a[], int lo, int hi, int key) {
    int left = lo;
    int right = hi;
    while (left <= right) {
        int mid = left + (right - left) / 2;
        if (a[mid] == key) {
            return mid;
        }
        if (a[mid] > key) {
            right = mid - 1;
        } else {
            left = mid + 1;
        }
    }
    return -1;
}

void reverse_iter(char s[], int lo, int hi) {
    int left = lo;
    int right = hi;
    while (left < right) {
        char tmp = s[left];
        s[left] = s[right];
        s[right] = tmp;
        left++;
        right--;
    }
}

void hanoi_iter(int n, char from, char to, char via) {
    if (n <= 0) {
        return;
    }
    static const int MAX_STACK = 256;
    int disk_stk[MAX_STACK];
    char from_stk[MAX_STACK];
    char to_stk[MAX_STACK];
    char via_stk[MAX_STACK];
    int top = 0;

    disk_stk[top] = n;
    from_stk[top] = from;
    to_stk[top] = to;
    via_stk[top] = via;
    top++;

    while (top > 0) {
        top--;
        int d = disk_stk[top];
        char f = from_stk[top];
        char t = to_stk[top];
        char v = via_stk[top];

        if (d == 1) {
            std::printf("Move disk 1 from %c to %c\n", f, t);
        } else {
            if (top + 3 <= MAX_STACK) {
                disk_stk[top] = d - 1;
                from_stk[top] = v;
                to_stk[top] = t;
                via_stk[top] = f;
                top++;

                disk_stk[top] = 1;
                from_stk[top] = f;
                to_stk[top] = t;
                via_stk[top] = v;
                top++;

                disk_stk[top] = d - 1;
                from_stk[top] = f;
                to_stk[top] = v;
                via_stk[top] = t;
                top++;
            }
        }
    }
}
