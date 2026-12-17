# Splay Tree implementation

A simple splay tree implementation and analisys for the Algorithmic Heritage
Initiative.

To compile and run the tests:

```
$ make && ./build/test
```

to build them with `-O2` optimization:

```
$ make optimized && ./build/otest
```

-- 

To compile and run the benchmarks (optimized `-O2`, without AddressSanitizer) and save the CSV output:

```
$ make bench && ./build/bench > results.csv
```

To verify zero memory leaks on the benchmark suite with AddressSanitizer:

```
$ make bench-asan && ./build/bench_asan > /dev/null
```

> Note (macOS): Homebrew's `g++` does not ship `libasan`. Pass `CXX=clang++`
> (e.g., `make CXX=clang++ && ./build/test` or `make CXX=clang++ bench-asan`)
> to run AddressSanitizer locally on macOS.
