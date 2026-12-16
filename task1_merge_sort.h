#ifndef AAD_TASK1_MERGE_SORT_H
#define AAD_TASK1_MERGE_SORT_H

#include "product.h"

#include <vector>

namespace aad {

// Task 1: Merge Sort divides the range in half, sorts each half, then merges.
// Time: O(n log n) in every case. Extra space: O(n).
inline void mergeSortRange(std::vector<Product>& products, int left, int mid,
                           int right, bool byProfit) {
    std::vector<Product> merged;
    int i = left;
    int j = mid + 1;
    while (i <= mid && j <= right) {
        const int leftKey = byProfit ? products[i].profit : products[i].price;
        const int rightKey = byProfit ? products[j].profit : products[j].price;
        if (leftKey <= rightKey) merged.push_back(products[i++]);
        else merged.push_back(products[j++]);
    }
    while (i <= mid) merged.push_back(products[i++]);
    while (j <= right) merged.push_back(products[j++]);
    for (int k = 0; k < static_cast<int>(merged.size()); ++k)
        products[left + k] = merged[k];
}

inline void mergeSort(std::vector<Product>& products, int left, int right, bool byProfit) {
    if (left >= right) return;
    const int mid = left + (right - left) / 2;
    mergeSort(products, left, mid, byProfit);
    mergeSort(products, mid + 1, right, byProfit);
    mergeSortRange(products, left, mid, right, byProfit);
}

} // namespace aad

#endif
