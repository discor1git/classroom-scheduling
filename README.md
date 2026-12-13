# Classroom Scheduling (COUNT / ROOMS / ENROLLMENTS)

**Team members:** <FULL NAME 1>, <FULL NAME 2>, <FULL NAME 3 if any>

C++17 program solving three related problems for a list of courses:
max number of courses in one room (greedy), minimum number of rooms
(greedy), max total enrollments in one room (dynamic programming).

## Files
- `Course.h` – the `Course` struct (include guard).
- `Algorithms.h` / `Algorithms.cpp` – merge sort (two orders), greedy
  selection, room allocation, DP (linear and binary-search versions sharing one
  helper), and three exhaustive checkers for tests. No `main`.
- `main.cpp` – reads input, runs the algorithms, prints COUNT, ROOMS, ENROLLMENTS.
- `tests.cpp` – doctest tests (doctest provides `main`), including the audit
  test for the faulty `p[j]` pseudo-code and seeded random comparison with
  exhaustive search.
- `doctest.h` – doctest 2.4.11, single header (the only external dependency, included).
- `testdata/` – `sample`, `empty`, `ties` input/output pairs.

## Build and run
Tested with: `g++ (Ubuntu 13.3.0-6ubuntu2~24.04.1) 13.3.0`
```
g++ -std=c++17 -Wall -Wextra -O2 -o main  main.cpp  Algorithms.cpp
g++ -std=c++17 -Wall -Wextra -O2 -o tests tests.cpp Algorithms.cpp
./main < testdata/sample.in > out.txt
diff out.txt testdata/sample.out && echo OK
./tests
```
Check all three samples:
```
for t in sample empty ties; do ./main < testdata/$t.in | diff - testdata/$t.out && echo "$t OK"; done
```
Random tests use fixed seeds (12345 and 777), so they are reproducible.

## Input format
First line `n`, then `n` lines: `name start finish enrollments` (times in minutes
from midnight). Ordering rules and tie-breaks follow the assignment.
