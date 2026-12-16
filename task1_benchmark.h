#ifndef AAD_TASK1_BENCHMARK_H
#define AAD_TASK1_BENCHMARK_H

#include "task1_merge_sort.h"
#include "task1_randomized_quick_sort.h"

#include <chrono>
#include <iostream>
#include <random>
#include <vector>

namespace aad {

// Task 1: Time both sorting algorithms on identical rows for each required size.
inline void benchmarkSorts(const std::vector<Product>& allProducts) {
    std::cout << "\nOne-run timing in microseconds (same source rows for both algorithms)\n";
    for (bool byProfit : {false, true}) {
        std::cout << "\nSort key: " << (byProfit ? "expected profit" : "price") << '\n';
        std::cout << "N, Merge Sort, Randomized QuickSort\n";
        for (int size : {100, 1000, 10000, 100000}) {
            if (size > static_cast<int>(allProducts.size())) continue;
            std::vector<Product> mergeInput(allProducts.begin(), allProducts.begin() + size);
            std::vector<Product> quickInput = mergeInput;
            const auto start = std::chrono::steady_clock::now();
            mergeSort(mergeInput, 0, size - 1, byProfit);
            const auto middle = std::chrono::steady_clock::now();
            std::mt19937 random(12345);
            randomizedQuickSort(quickInput, 0, size - 1, byProfit, random);
            const auto end = std::chrono::steady_clock::now();
            const auto mergeUs = std::chrono::duration_cast<std::chrono::microseconds>(middle - start).count();
            const auto quickUs = std::chrono::duration_cast<std::chrono::microseconds>(end - middle).count();
            std::cout << size << ", " << mergeUs << ", " << quickUs << '\n';
        }
    }
}

} // namespace aad

#endif
