#include <iostream>
#include <thread>
#include <vector>
#include <chrono>
#include <atomic>
#include <string>
#include "kvstore.h"

const int DURATION_MS = 2000;
const int NUM_KEYS = 1000;

std::vector<std::string> make_keys() {
    std::vector<std::string> keys;
    for (int i = 0; i < NUM_KEYS; i++)
        keys.push_back(std::to_string(i));
    return keys;
}

// Safe multi-threaded benchmark
long long benchmark_safe(const std::vector<std::string>& keys, int num_threads) {
    KVStore store;
    for (const auto& k : keys) store.set(k, "value");

    std::atomic<long long> total_ops{0};
    std::vector<std::thread> threads;
    auto end_time = std::chrono::high_resolution_clock::now() +
                    std::chrono::milliseconds(DURATION_MS);

    for (int t = 0; t < num_threads; t++) {
        threads.emplace_back([&store, &keys, &total_ops, end_time]() {
            long long ops = 0;
            while (std::chrono::high_resolution_clock::now() < end_time) {
                store.get(keys[ops % NUM_KEYS]);
                ops++;
            }
            total_ops += ops;
        });
    }
    for (auto& t : threads) t.join();
    return total_ops.load();
}

// Unsafe multi-threaded benchmark - demonstrates data race risk
long long benchmark_unsafe(const std::vector<std::string>& keys, int num_threads) {
    UnsafeKVStore store;
    for (const auto& k : keys) store.set(k, "value");

    std::atomic<long long> total_ops{0};
    std::vector<std::thread> threads;
    auto end_time = std::chrono::high_resolution_clock::now() +
                    std::chrono::milliseconds(DURATION_MS);

    for (int t = 0; t < num_threads; t++) {
        threads.emplace_back([&store, &keys, &total_ops, end_time]() {
            long long ops = 0;
            while (std::chrono::high_resolution_clock::now() < end_time) {
                store.get(keys[ops % NUM_KEYS]);
                ops++;
            }
            total_ops += ops;
        });
    }
    for (auto& t : threads) t.join();
    return total_ops.load();
}

// Single-threaded baseline
long long benchmark_single(const std::vector<std::string>& keys) {
    KVStore store;
    for (const auto& k : keys) store.set(k, "value");

    long long ops = 0;
    auto end_time = std::chrono::high_resolution_clock::now() +
                    std::chrono::milliseconds(DURATION_MS);
    while (std::chrono::high_resolution_clock::now() < end_time) {
        store.get(keys[ops % NUM_KEYS]);
        ops++;
    }
    return ops;
}

int main() {
    auto keys = make_keys();

    std::cout << "=== KVStore Benchmark: Safety vs Performance ===" << std::endl;
    std::cout << "Duration: " << DURATION_MS << "ms per test | Keys: " << NUM_KEYS << std::endl << std::endl;

    long long single = benchmark_single(keys);
    std::cout << "Single-threaded (safe):          " << single / 1000 << "K ops" << std::endl;

    long long safe4 = benchmark_safe(keys, 4);
    std::cout << "Multi-threaded safe (4 threads): " << safe4 / 1000 << "K ops" << std::endl;

    long long unsafe4 = benchmark_unsafe(keys, 4);
    std::cout << "Multi-threaded unsafe (4 threads): " << unsafe4 / 1000 << "K ops  [data races possible]" << std::endl;

    std::cout << std::endl;
    std::cout << "Lock overhead cost: " << (float)unsafe4 / safe4 << "x faster without locks" << std::endl;
    std::cout << "Safe throughput vs single: " << (float)safe4 / single << "x" << std::endl;

    return 0;
}