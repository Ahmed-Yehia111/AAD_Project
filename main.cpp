#include <algorithm>
#include <chrono>
#include <fstream>
#include <iostream>
#include <random>
#include <sstream>
#include <string>
#include <vector>

struct Product {
    int id;
    std::string name;
    int price;
    int weight;
    int priority;
    int profit;
};

void printProduct(const Product& product);

// The four task headers use this shared product type defined in main.cpp.
#include "merge_sort.h"
#include "randomized_quick_sort.h"
#include "quick_selection.h"
#include "knapsack.h"

std::vector<Product> loadProducts(const std::string& filename) {
    std::ifstream file(filename);
    std::vector<Product> products;
    std::string line;
    std::getline(file, line); // Skip the CSV header.
    while (std::getline(file, line)) {
        std::stringstream row(line);
        std::string field;
        Product product{};
        std::getline(row, field, ','); product.id = std::stoi(field);
        std::getline(row, product.name, ',');
        std::getline(row, field, ','); product.price = std::stoi(field);
        std::getline(row, field, ','); product.weight = std::stoi(field);
        std::getline(row, field, ','); product.priority = std::stoi(field);
        std::getline(row, field, ','); product.profit = std::stoi(field);
        products.push_back(product);
    }
    return products;
}

void printProduct(const Product& product) {
    std::cout << "ID " << product.id << " | " << product.name
              << " | price " << product.price << " | weight " << product.weight
              << " | priority " << product.priority << " | profit " << product.profit << '\n';
}

void showSortedProducts(const std::vector<Product>& products) {
    const int count = static_cast<int>(products.size());
    if (count <= 100) {
        for (const Product& product : products) printProduct(product);
        return;
    }
    for (int i = 0; i < 5; ++i) printProduct(products[i]);
    std::cout << "... (" << count - 10 << " products omitted) ...\n";
    for (int i = count - 5; i < count; ++i) printProduct(products[i]);
}

// Task 1 timing helper: compare both sorting algorithms on identical input rows.
void benchmarkSorts(const std::vector<Product>& allProducts) {
    std::cout << "\nOne-run timing in microseconds (same source rows for both algorithms)\n";
    for (bool byProfit : {false, true}) {
        std::cout << "\nSort key: " << (byProfit ? "expected profit" : "price") << '\n'
                  << "N, Merge Sort, Randomized QuickSort\n";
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

// Task 3 theory companion: recurrence and the expected QuickSort bound.
void printComplexityNotes() {
    std::cout << "\nTask 3: Divide and Conquer Complexity\n"
              << "Merge Sort splits into two halves and merges in linear time.\n"
              << "Recurrence: T(n) = 2T(n/2) + Theta(n); solution: Theta(n log n).\n"
              << "Randomized QuickSort expected time: Theta(n log n); worst case: Theta(n^2).\n"
              << "Compare measured growth with n log n; timings depend on machine and input.\n";
}

// Task 5 short evaluation notes; the report contains the full discussion.
void printEvaluationSummary() {
    std::cout << "\nTask 5: Evaluation Summary\n"
              << "Merge Sort guarantees O(n log n) time but uses O(n) extra space.\n"
              << "Randomized QuickSort is usually fast, with an O(n^2) worst case.\n"
              << "Quickselect avoids a full sort when only one ranked product is needed.\n"
              << "Knapsack DP is optimal, but its O(nW) table grows with capacity.\n"
              << "Possible improvements: repeat timings, validate CSV, and reduce DP memory.\n";
}

int main(int argc, char* argv[]) {
    const std::string path = argc > 1 ? argv[1] : "data/products.csv";
    const std::vector<Product> allProducts = loadProducts(path);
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
    const std::vector<Product> products(allProducts.begin(), allProducts.begin() + activeSize);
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
            std::vector<Product> sorted = products;
            const bool byProfit = choice == 2 || choice == 4;
            if (choice <= 2) {
                mergeSort(sorted, 0, static_cast<int>(sorted.size()) - 1, byProfit);
            } else {
                std::mt19937 random(12345);
                randomizedQuickSort(sorted, 0, static_cast<int>(sorted.size()) - 1,
                                    byProfit, random);
            }
            std::cout << "Sorted ascending by " << (byProfit ? "profit" : "price")
                      << ". Sorted product rows:\n";
            showSortedProducts(sorted);
        } else if (choice == 5 || choice == 7) {
            int rank;
            std::cout << "Enter k (1-based): ";
            std::cin >> rank;
            if (rank < 1 || rank > static_cast<int>(products.size())) {
                std::cout << "k is outside the available range.\n";
            } else {
                const bool byProfit = choice == 7;
                const Product product = quickSelect(products, rank, byProfit, byProfit);
                std::cout << "Rank " << rank
                          << (byProfit ? " most profitable: " : " cheapest: ");
                printProduct(product);
            }
        } else if (choice == 6) {
            const int count = static_cast<int>(products.size());
            if (count % 2) {
                std::cout << "Median product price: "
                          << quickSelect(products, count / 2 + 1, false).price << '\n';
            } else {
                const int lower = quickSelect(products, count / 2, false).price;
                const int upper = quickSelect(products, count / 2 + 1, false).price;
                std::cout << "Median price (average of middle two): "
                          << (lower + upper) / 2.0 << '\n';
            }
        } else if (choice == 8) {
            runKnapsack();
        } else if (choice == 9) {
            benchmarkSorts(allProducts);
        } else if (choice == 10) {
            runSelectionDemo();
        } else if (choice == 11) {
            printComplexityNotes();
        } else if (choice == 12) {
            printEvaluationSummary();
        } else if (choice != 0) {
            std::cout << "Choose one of the listed options.\n";
        }
    }
    return 0;
}
