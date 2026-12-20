# Splay Tree implementation

A simple splay tree implementation and analysis for the Algorithmic Heritage
Initiative.

## Tests

To compile and run the tests:

```
$ make && ./build/test
```

To build them with `-O2` optimization:

```
$ make optimized && ./build/otest
```

## Benchmarks

To compile and run the benchmarks (optimized `-O2`, without AddressSanitizer) and save the CSV output:

```
$ make bench && ./build/bench > results.csv
```

To verify zero memory leaks on the benchmark suite with AddressSanitizer:

```
$ make bench-asan && ./build/bench_asan > /dev/null
```

> Note (macOS): Homebrew's `g++` does not ship `libasan`. Use Clang to run
> AddressSanitizer locally on macOS (`make CXX=clang++ ...`).
 
## Effort division

- Cavasin, Mattia: introduction, history and applications.
- Stanzial, Leonardo: complexity analysis, benchmarks and legacy.
- Taffarello, Davide: implementation, testing and pseudo-code
