#ifndef AAD_RANDOMIZED_QUICK_SORT_H
#define AAD_RANDOMIZED_QUICK_SORT_H

#include <algorithm>
#include <random>
#include <vector>

// Task 1: choose a random pivot, partition in place, then sort both sides.
// Expected time: O(n log n). Worst case: O(n^2). Expected stack: O(log n).
inline void randomizedQuickSort(std::vector<Product>& products, int left, int right,
                                bool byProfit, std::mt19937& random) {
    if (left >= right) return;
    const auto key = [&](const Product& product) {
        return byProfit ? product.profit : product.price;
    };
    std::uniform_int_distribution<int> choosePivot(left, right);
    const int pivot = key(products[choosePivot(random)]);
    int i = left;
    int j = right;
    while (i <= j) {
        while (key(products[i]) < pivot) ++i;
        while (key(products[j]) > pivot) --j;
        if (i <= j) std::swap(products[i++], products[j--]);
    }
    if (left < j) randomizedQuickSort(products, left, j, byProfit, random);
    if (i < right) randomizedQuickSort(products, i, right, byProfit, random);
}

#endif
