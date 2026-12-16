#include "product_display.h"
#include "product_io.h"
#include "task1_benchmark.h"
#include "task1_merge_sort.h"
#include "task1_randomized_quick_sort.h"
#include "task2_selection.h"
#include "task3_complexity.h"
#include "task4_knapsack.h"
#include "task5_evaluation.h"

#include <algorithm>
#include <iostream>
#include <random>
#include <string>
#include <vector>

int main(int argc, char* argv[]) {
    const std::string path = argc > 1 ? argv[1] : "data/products.csv";
    const std::vector<aad::Product> allProducts = aad::loadProducts(path);
    if (allProducts.empty()) {
        std::cerr << "Could not read products from " << path
                  << ". Run from the project folder or pass the CSV path.\n";
        return 1;
    }

    std::cout << "Smart Resource Allocation | CSV contains " << allProducts.size() << " products\n";
    std::cout << "Choose the active data size (100, 1000, 10000, or 100000; default 100000): ";
    int requestedSize = 100000;
    if (!(std::cin >> requestedSize)) return 0;
    if (requestedSize != 100 && requestedSize != 1000 &&
        requestedSize != 10000 && requestedSize != 100000) {
        std::cout << "Using 100000 products.\n";
        requestedSize = 100000;
    }
    const int activeSize = std::min(requestedSize, static_cast<int>(allProducts.size()));
    const std::vector<aad::Product> products(allProducts.begin(), allProducts.begin() + activeSize);
    std::cout << "Active data size: " << products.size() << " products\n";

    int choice = -1;
    while (choice != 0) {
        std::cout << "\n1 Merge Sort by price\n2 Merge Sort by profit\n"
                  << "3 Randomized QuickSort by price\n4 Randomized QuickSort by profit\n"
                  << "5 kth cheapest\n6 median price\n7 kth most profitable\n"
                  << "8 Knapsack sample\n9 Compare sorting times\n"
                  << "10 Quickselect sample verification\n11 Task 3 complexity notes\n"
                  << "12 Task 5 evaluation summary\n0 Exit\nChoice: ";
        if (!(std::cin >> choice)) break;

        if (choice >= 1 && choice <= 4) {
            std::vector<aad::Product> sorted = products;
            const bool byProfit = choice == 2 || choice == 4;
            if (choice <= 2) {
                aad::mergeSort(sorted, 0, static_cast<int>(sorted.size()) - 1, byProfit);
            } else {
                std::mt19937 random(12345);
                aad::randomizedQuickSort(sorted, 0, static_cast<int>(sorted.size()) - 1,
                                         byProfit, random);
            }
            std::cout << "Sorted ascending by " << (byProfit ? "profit" : "price")
                      << ". Sorted product rows:\n";
            aad::showSortedProducts(sorted);
        } else if (choice == 5 || choice == 7) {
            int rank;
            std::cout << "Enter k (1-based): ";
            std::cin >> rank;
            if (rank < 1 || rank > static_cast<int>(products.size())) {
                std::cout << "k is outside the available range.\n";
            } else {
                const bool byProfit = choice == 7;
                const aad::Product product = aad::quickSelect(products, rank, byProfit, byProfit);
                std::cout << "Rank " << rank
                          << (byProfit ? " most profitable: " : " cheapest: ");
                aad::printProduct(product);
            }
        } else if (choice == 6) {
            const int count = static_cast<int>(products.size());
            if (count % 2) {
                std::cout << "Median product price: "
                          << aad::quickSelect(products, count / 2 + 1, false).price << '\n';
            } else {
                const int lower = aad::quickSelect(products, count / 2, false).price;
                const int upper = aad::quickSelect(products, count / 2 + 1, false).price;
                std::cout << "Median price (average of middle two): "
                          << (lower + upper) / 2.0 << '\n';
            }
        } else if (choice == 8) {
            aad::runKnapsack();
        } else if (choice == 9) {
            aad::benchmarkSorts(allProducts);
        } else if (choice == 10) {
            aad::runSelectionDemo();
        } else if (choice == 11) {
            aad::printComplexityAnalysis();
        } else if (choice == 12) {
            aad::printEvaluationSummary();
        } else if (choice != 0) {
            std::cout << "Choose one of the listed options.\n";
        }
    }
    return 0;
}
