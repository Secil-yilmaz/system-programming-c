#ifndef ITERATIVE_H
#define ITERATIVE_H

unsigned long long factorial_iter(int n);
unsigned long long fib_iter(int n);
long long multiply_iter(long long a, int b);
unsigned long long power_iter(unsigned long long base, unsigned int exp);
unsigned long long gcd_iter(unsigned long long a, unsigned long long b);
int binary_search_iter(const int a[], int lo, int hi, int key);
void reverse_iter(char s[], int lo, int hi);
void hanoi_iter(int n, char from, char to, char via);

#endif
