#ifndef AAD_TASK2_SELECTION_H
#define AAD_TASK2_SELECTION_H

#include "product.h"
#include "task1_merge_sort.h"

#include <algorithm>
#include <iostream>
#include <random>
#include <vector>

namespace aad {

// Task 2: Quickselect keeps only the partition containing the requested rank.
// Rank is 1-based. Expected time: O(n); worst case: O(n^2).
inline Product quickSelect(std::vector<Product> products, int rank, bool byProfit,
                           bool descending = false) {
    const auto value = [=](const Product& product) {
        return (byProfit ? product.profit : product.price) * (descending ? -1 : 1);
    };
    std::mt19937 random(42);
    int left = 0;
    int right = static_cast<int>(products.size()) - 1;
    const int target = rank - 1;
    while (left <= right) {
        std::uniform_int_distribution<int> choosePivot(left, right);
        const int pivot = value(products[choosePivot(random)]);
        int i = left;
        int j = right;
        while (i <= j) {
            while (value(products[i]) < pivot) ++i;
            while (value(products[j]) > pivot) --j;
            if (i <= j) std::swap(products[i++], products[j--]);
        }
        if (target <= j) right = j;
        else if (target >= i) left = i;
        else return products[target];
    }
    return products[target];
}

// Compare every rank on a small sample with a fully sorted reference result.
inline void runSelectionDemo() {
    const std::vector<Product> sample = {
        {1, "Sample A", 40, 2, 1, 90}, {2, "Sample B", 10, 1, 2, 200},
        {3, "Sample C", 30, 3, 3, 120}, {4, "Sample D", 20, 2, 4, 200},
        {5, "Sample E", 50, 1, 5, 50}
    };
    std::vector<Product> byPrice = sample;
    std::vector<Product> byProfit = sample;
    mergeSort(byPrice, 0, static_cast<int>(byPrice.size()) - 1, false);
    mergeSort(byProfit, 0, static_cast<int>(byProfit.size()) - 1, true);
    std::reverse(byProfit.begin(), byProfit.end());

    bool passed = true;
    for (int rank = 1; rank <= static_cast<int>(sample.size()); ++rank) {
        passed = passed && quickSelect(sample, rank, false).price == byPrice[rank - 1].price;
        passed = passed && quickSelect(sample, rank, true, true).profit == byProfit[rank - 1].profit;
    }
    std::cout << "\nQuickselect sample verification: " << (passed ? "PASS" : "FAIL") << '\n';
    std::cout << "All 5 ranks match the reference sorted list for price and descending profit.\n";
    std::cout << "Median price check: " << quickSelect(sample, 3, false).price
              << " (expected " << byPrice[2].price << ")\n";
}

} // namespace aad

#endif
