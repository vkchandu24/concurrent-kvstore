#include <iostream>
#include <thread>
#include <vector>
#include "kvstore.h"

int main() {
    std::cout << "=== KVStore Benchmark ===" << std::endl;
    std::cout << "Operations per test: " << NUM_OPERATIONS << std::endl << std::endl;

    {
        KVStore store;
        long long single = benchmark_single(store);
        std::cout << "Single-threaded: " << single << "ms" << std::endl;
    }

    {
        KVStore store;
        long long multi4 = benchmark_multi(store, 4);
        std::cout << "Multi-threaded (4 threads): " << multi4 << "ms" << std::endl;
    }

    {
        KVStore store;
        long long multi8 = benchmark_multi(store, 8);
        std::cout << "Multi-threaded (8 threads): " << multi8 << "ms" << std::endl;
    }

    return 0;
}