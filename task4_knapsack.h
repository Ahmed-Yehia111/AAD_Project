#ifndef AAD_TASK4_KNAPSACK_H
#define AAD_TASK4_KNAPSACK_H

#include "product.h"
#include "product_display.h"

#include <algorithm>
#include <iostream>
#include <vector>

namespace aad {

// Task 4: DP[i][w] is the best profit from the first i items at capacity w.
// Time and table space: O(number of items * capacity). Backtracking restores the chosen items.
inline void runKnapsack() {
    const std::vector<Product> items = {
        {1, "Laptop", 900, 3, 5, 1200}, {2, "Camera", 500, 2, 4, 800},
        {3, "Tablet", 350, 1, 3, 500}, {4, "Speaker", 180, 2, 2, 260},
        {5, "Headphones", 120, 1, 3, 220}, {6, "Monitor", 400, 4, 4, 600}
    };
    const int capacity = 7;
    const int count = static_cast<int>(items.size());
    std::vector<std::vector<int>> dp(count + 1, std::vector<int>(capacity + 1, 0));
    for (int i = 1; i <= count; ++i) {
        for (int available = 0; available <= capacity; ++available) {
            dp[i][available] = dp[i - 1][available];
            if (items[i - 1].weight <= available) {
                dp[i][available] = std::max(
                    dp[i][available],
                    items[i - 1].profit + dp[i - 1][available - items[i - 1].weight]);
            }
        }
    }

    std::vector<Product> selected;
    int available = capacity;
    int totalWeight = 0;
    for (int i = count; i > 0; --i) {
        if (dp[i][available] != dp[i - 1][available]) {
            selected.push_back(items[i - 1]);
            available -= items[i - 1].weight;
            totalWeight += items[i - 1].weight;
        }
    }

    std::cout << "\n0/1 Knapsack sample (capacity " << capacity << ")\n"
              << "Maximum profit: " << dp[count][capacity] << "\nSelected products:\n";
    for (const Product& product : selected) printProduct(product);
    std::cout << "Total weight: " << totalWeight << " / " << capacity << '\n';
    std::cout << "DP table (rows = products considered; columns = capacity 0.." << capacity << ")\n";
    for (const std::vector<int>& row : dp) {
        for (int value : row) std::cout << value << ' ';
        std::cout << '\n';
    }
}

} // namespace aad

#endif
