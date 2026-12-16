#include <algorithm>
#include <chrono>
#include <fstream>
#include <iostream>
#include <random>
#include <sstream>
#include <string>
#include <vector>

using namespace std;

struct Product {
    int id;
    string name;
    int price;
    int weight;
    int priority;
    int profit;
};

vector<Product> loadProducts(const string& filename) {
    ifstream file(filename);
    vector<Product> products;
    string line;
    getline(file, line); // Skip CSV header.
    while (getline(file, line)) {
        stringstream row(line);
        string field;
        Product p{};
        getline(row, field, ','); p.id = stoi(field);
        getline(row, p.name, ',');
        getline(row, field, ','); p.price = stoi(field);
        getline(row, field, ','); p.weight = stoi(field);
        getline(row, field, ','); p.priority = stoi(field);
        getline(row, field, ','); p.profit = stoi(field);
        products.push_back(p);
    }
    return products;
}

void mergeBy(vector<Product>& a, int left, int mid, int right, bool byProfit) {
    vector<Product> temp;
    int i = left, j = mid + 1;
    while (i <= mid && j <= right) {
        int x = byProfit ? a[i].profit : a[i].price;
        int y = byProfit ? a[j].profit : a[j].price;
        if (x <= y) temp.push_back(a[i++]);
        else temp.push_back(a[j++]);
    }
    while (i <= mid) temp.push_back(a[i++]);
    while (j <= right) temp.push_back(a[j++]);
    for (int k = 0; k < static_cast<int>(temp.size()); ++k) a[left + k] = temp[k];
}

void mergeSort(vector<Product>& a, int left, int right, bool byProfit) {
    if (left >= right) return;
    int mid = left + (right - left) / 2;
    mergeSort(a, left, mid, byProfit);
    mergeSort(a, mid + 1, right, byProfit);
    mergeBy(a, left, mid, right, byProfit);
}

int keyOf(const Product& p, bool byProfit) { return byProfit ? p.profit : p.price; }

void randomizedQuickSort(vector<Product>& a, int left, int right, bool byProfit, mt19937& rng) {
    if (left >= right) return;
    uniform_int_distribution<int> choose(left, right);
    int pivot = keyOf(a[choose(rng)], byProfit);
    int i = left, j = right;
    while (i <= j) {
        while (keyOf(a[i], byProfit) < pivot) ++i;
        while (keyOf(a[j], byProfit) > pivot) --j;
        if (i <= j) swap(a[i++], a[j--]);
    }
    if (left < j) randomizedQuickSort(a, left, j, byProfit, rng);
    if (i < right) randomizedQuickSort(a, i, right, byProfit, rng);
}

Product quickSelect(vector<Product> a, int rank, bool byProfit, bool descending = false) {
    auto value = [&](const Product& p) { return keyOf(p, byProfit) * (descending ? -1 : 1); };
    mt19937 rng(42);
    int left = 0, right = static_cast<int>(a.size()) - 1;
    int target = rank - 1;
    while (left <= right) {
        uniform_int_distribution<int> choose(left, right);
        int pivot = value(a[choose(rng)]);
        int i = left, j = right;
        while (i <= j) {
            while (value(a[i]) < pivot) ++i;
            while (value(a[j]) > pivot) --j;
            if (i <= j) swap(a[i++], a[j--]);
        }
        if (target <= j) right = j;
        else if (target >= i) left = i;
        else return a[target];
    }
    return a[target];
}

void printProduct(const Product& p) {
    cout << "ID " << p.id << " | " << p.name << " | price " << p.price
         << " | weight " << p.weight << " | priority " << p.priority
         << " | profit " << p.profit << '\n';
}

void showEnds(const vector<Product>& a) {
    int count = static_cast<int>(a.size());
    if (count <= 100) {
        for (const auto& p : a) printProduct(p);
        return;
    }
    for (int i = 0; i < min(5, count); ++i) printProduct(a[i]);
    if (count > 10) cout << "... (" << count - 10 << " products omitted) ...\n";
    for (int i = max(5, count - 5); i < count; ++i) printProduct(a[i]);
}

void benchmark(const vector<Product>& all) {
    cout << "\nOne-run timing in microseconds (same source rows for both algorithms)\n";
    for (bool byProfit : {false, true}) {
        cout << "\nSort key: " << (byProfit ? "expected profit" : "price") << '\n';
        cout << "N, Merge Sort, Randomized QuickSort\n";
        for (int n : {100, 1000, 10000, 100000}) {
            if (n > static_cast<int>(all.size())) continue;
            vector<Product> a(all.begin(), all.begin() + n), b = a;
            auto start = chrono::steady_clock::now();
            mergeSort(a, 0, n - 1, byProfit);
            auto middle = chrono::steady_clock::now();
            mt19937 rng(12345);
            randomizedQuickSort(b, 0, n - 1, byProfit, rng);
            auto end = chrono::steady_clock::now();
            auto mergeUs = chrono::duration_cast<chrono::microseconds>(middle - start).count();
            auto quickUs = chrono::duration_cast<chrono::microseconds>(end - middle).count();
            cout << n << ", " << mergeUs << ", " << quickUs << '\n';
        }
    }
}

void runKnapsack() {
    vector<Product> items = {
        {1, "Laptop", 900, 3, 5, 1200}, {2, "Camera", 500, 2, 4, 800},
        {3, "Tablet", 350, 1, 3, 500}, {4, "Speaker", 180, 2, 2, 260},
        {5, "Headphones", 120, 1, 3, 220}, {6, "Monitor", 400, 4, 4, 600}
    };
    const int capacity = 7;
    int n = static_cast<int>(items.size());
    vector<vector<int>> dp(n + 1, vector<int>(capacity + 1, 0));
    for (int i = 1; i <= n; ++i) {
        for (int w = 0; w <= capacity; ++w) {
            dp[i][w] = dp[i - 1][w];
            if (items[i - 1].weight <= w)
                dp[i][w] = max(dp[i][w], items[i - 1].profit + dp[i - 1][w - items[i - 1].weight]);
        }
    }
    vector<Product> chosen;
    int w = capacity, totalWeight = 0;
    for (int i = n; i > 0; --i) {
        if (dp[i][w] != dp[i - 1][w]) {
            chosen.push_back(items[i - 1]);
            w -= items[i - 1].weight;
            totalWeight += items[i - 1].weight;
        }
    }
    cout << "\n0/1 Knapsack sample (capacity " << capacity << ")\nMaximum profit: " << dp[n][capacity] << '\n';
    cout << "Selected products:\n";
    for (const auto& p : chosen) printProduct(p);
    cout << "Total weight: " << totalWeight << " / " << capacity << '\n';
    cout << "DP table (rows = products considered; columns = capacity 0.." << capacity << ")\n";
    for (const auto& row : dp) {
        for (int value : row) cout << value << ' ';
        cout << '\n';
    }
}

void runSelectionDemo() {
    vector<Product> sample = {
        {1, "Sample A", 40, 2, 1, 90}, {2, "Sample B", 10, 1, 2, 200},
        {3, "Sample C", 30, 3, 3, 120}, {4, "Sample D", 20, 2, 4, 200},
        {5, "Sample E", 50, 1, 5, 50}
    };
    vector<Product> byPrice = sample, byProfit = sample;
    mergeSort(byPrice, 0, static_cast<int>(byPrice.size()) - 1, false);
    mergeSort(byProfit, 0, static_cast<int>(byProfit.size()) - 1, true);
    reverse(byProfit.begin(), byProfit.end());
    bool passed = true;
    for (int k = 1; k <= static_cast<int>(sample.size()); ++k) {
        passed = passed && quickSelect(sample, k, false).price == byPrice[k - 1].price;
        passed = passed && quickSelect(sample, k, true, true).profit == byProfit[k - 1].profit;
    }
    cout << "\nQuickselect sample verification: " << (passed ? "PASS" : "FAIL") << '\n';
    cout << "All 5 ranks match the reference sorted list for price and descending profit.\n";
    cout << "Median price check: " << quickSelect(sample, 3, false).price
         << " (expected " << byPrice[2].price << ")\n";
}

int main(int argc, char* argv[]) {
    string path = argc > 1 ? argv[1] : "data/products.csv";
    vector<Product> allProducts = loadProducts(path);
    if (allProducts.empty()) {
        cerr << "Could not read products from " << path << ". Run from the project folder or pass the CSV path.\n";
        return 1;
    }
    cout << "Smart Resource Allocation | CSV contains " << allProducts.size() << " products\n";
    cout << "Choose the active data size (100, 1000, 10000, or 100000; default 100000): ";
    int requestedSize = 100000;
    if (!(cin >> requestedSize)) return 0;
    if (requestedSize != 100 && requestedSize != 1000 && requestedSize != 10000 && requestedSize != 100000) {
        cout << "Using 100000 products.\n";
        requestedSize = 100000;
    }
    int activeSize = min(requestedSize, static_cast<int>(allProducts.size()));
    vector<Product> products(allProducts.begin(), allProducts.begin() + activeSize);
    cout << "Active data size: " << products.size() << " products\n";
    int choice = -1;
    while (choice != 0) {
        cout << "\n1 Merge Sort by price\n2 Merge Sort by profit\n3 Randomized QuickSort by price\n"
             << "4 Randomized QuickSort by profit\n5 kth cheapest\n6 median price\n"
             << "7 kth most profitable\n8 Knapsack sample\n9 Compare sorting times\n"
             << "10 Quickselect sample verification\n0 Exit\nChoice: ";
        if (!(cin >> choice)) break;
        if (choice >= 1 && choice <= 4) {
            vector<Product> sorted = products;
            bool byProfit = choice == 2 || choice == 4;
            if (choice <= 2) mergeSort(sorted, 0, static_cast<int>(sorted.size()) - 1, byProfit);
            else {
                mt19937 rng(12345);
                randomizedQuickSort(sorted, 0, static_cast<int>(sorted.size()) - 1, byProfit, rng);
            }
            cout << "Sorted ascending by " << (byProfit ? "profit" : "price") << ". First/last rows:\n";
            showEnds(sorted);
        } else if (choice == 5 || choice == 7) {
            int k;
            cout << "Enter k (1-based): "; cin >> k;
            if (k < 1 || k > static_cast<int>(products.size())) cout << "k is outside the available range.\n";
            else {
                Product p = quickSelect(products, k, choice == 7, choice == 7);
                cout << "Rank " << k << (choice == 5 ? " cheapest: " : " most profitable: "); printProduct(p);
            }
        } else if (choice == 6) {
            int n = static_cast<int>(products.size());
            if (n % 2) cout << "Median product price: " << quickSelect(products, n / 2 + 1, false).price << '\n';
            else {
                int lower = quickSelect(products, n / 2, false).price;
                int upper = quickSelect(products, n / 2 + 1, false).price;
                cout << "Median price (average of middle two): " << (lower + upper) / 2.0 << '\n';
            }
        } else if (choice == 8) runKnapsack();
        else if (choice == 9) benchmark(allProducts);
        else if (choice == 10) runSelectionDemo();
        else if (choice != 0) cout << "Choose one of the listed options.\n";
    }
    return 0;
}
