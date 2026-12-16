#ifndef AAD_TASK1_RANDOMIZED_QUICK_SORT_H
#define AAD_TASK1_RANDOMIZED_QUICK_SORT_H

#include "product.h"

#include <algorithm>
#include <random>
#include <vector>

namespace aad {

inline int productSortKey(const Product& product, bool byProfit) {
    return byProfit ? product.profit : product.price;
}

// Task 1: Randomized QuickSort chooses a random pivot and partitions in place.
// Expected time: O(n log n). Worst case: O(n^2). Expected stack space: O(log n).
inline void randomizedQuickSort(std::vector<Product>& products, int left, int right,
                                bool byProfit, std::mt19937& random) {
    if (left >= right) return;
    std::uniform_int_distribution<int> choosePivot(left, right);
    const int pivot = productSortKey(products[choosePivot(random)], byProfit);
    int i = left;
    int j = right;
    while (i <= j) {
        while (productSortKey(products[i], byProfit) < pivot) ++i;
        while (productSortKey(products[j], byProfit) > pivot) --j;
        if (i <= j) std::swap(products[i++], products[j--]);
    }
    if (left < j) randomizedQuickSort(products, left, j, byProfit, random);
    if (i < right) randomizedQuickSort(products, i, right, byProfit, random);
}

} // namespace aad

#endif
