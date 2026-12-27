#ifndef RECURSION_H
#define RECURSION_H

#include <cstddef>

unsigned long long factorial_rec(int n, long *calls = nullptr);
unsigned long long fib_rec(int n, long *calls);
unsigned long long fib_memo_rec(int n, unsigned long long memo[], long *calls);
long long multiply_rec(long long a, int b);
unsigned long long power_rec(unsigned long long base, unsigned int exp);
unsigned long long gcd_rec(unsigned long long a, unsigned long long b);
int binary_search_rec(const int a[], int lo, int hi, int key);
void reverse_rec(char s[], int lo, int hi);
void hanoi_rec(int n, char from, char to, char via);

#endif
