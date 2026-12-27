# COMP 205 – Systems Programming (Term Project)

Five C++17 coursework projects for COMP 205 – Systems Programming at MEF University, built and tested on Ubuntu Linux / WSL with `g++ -std=c++17 -Wall -Wextra`.

## Projects
- `project1/` – Number Analyzer and Bit Calculator: interactive console menu for type sizes, number checks, base conversions, bitwise operations, and overflow/division tests.
- `project2/` – `textstat`: CLI text tool using fixed-size `char[]` buffers and `fgets()` with `-c`, `-f`, `-t`, `-r`, and `-h` flags.
- `project3/` – Recursion Lab: recursive and iterative implementations (including memoized Fibonacci and Tower of Hanoi) with call counts and timing comparisons.
- `project4/` – Student Records and Grading System: nested structs, weighted averages, sorting, file save/load, and `=` vs. `memcpy` / `sizeof` checks.
- `project5/` – Dynamic Integer Library & Prime Sieve: `DynArray` with `malloc`/`realloc`/`free` and pointer arithmetic, plus Sieve of Eratosthenes (`new[]`/`delete[]`), checked with Valgrind.

## Build & Run
Each folder has its own `Makefile`:

cd project1
make clean && make

For `project5`, memory checks were run with `valgrind --leak-check=full ./primes 100`.
