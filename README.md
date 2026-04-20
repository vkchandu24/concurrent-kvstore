# Thread-Safe Concurrent Key-Value Store

A high-performance, thread-safe in-memory key-value store implemented in C++ using `std::shared_mutex` for concurrent read/write access.

## Architecture

- **Safe KVStore**: Uses `std::shared_mutex` allowing multiple concurrent readers with exclusive writer access
- **Unsafe KVStore**: No locking, demonstrates data race risk
- **Benchmark suite**: Measures throughput tradeoffs between safety and performance

## Benchmark Results (Apple M-series, 2000ms per test)

| Configuration | Throughput |
|---|---|
| Single-threaded (safe) | ~69M ops/sec |
| Multi-threaded safe (4 threads) | ~19M ops/sec |
| Multi-threaded unsafe (4 threads) | ~400M ops/sec |

**Key finding:** Thread safety via shared_mutex introduces ~20x overhead vs unsafe access, demonstrating the real cost of preventing data races in concurrent systems.

## Build & Run

```bash
make          # builds main demo
make benchmark  # builds benchmark suite
./main
./benchmark_runner
```

## Tech Stack

- C++17
- std::shared_mutex, std::thread, std::atomic
- Apple clang 17 / ARM64