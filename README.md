# Smart Resource Allocation and Optimization

A small C++17 practical-exam project covering Merge Sort, Randomized QuickSort, Quickselect, and 0/1 Knapsack.

## Source files

The project uses four task headers plus `main.cpp`. `main.cpp` holds the shared product structure, CSV loading, timing, display helpers, menu, and written analysis notes.

| File | Purpose |
| --- | --- |
| `merge_sort.h` | Merge Sort, with a short explanation and complexity comment |
| `randomized_quick_sort.h` | Randomized QuickSort, including its expected/worst-case complexity |
| `quick_selection.h` | Quickselect for ranked products and a sample correctness check |
| `knapsack.h` | 0/1 Knapsack DP, reconstruction, and result table |
| `main.cpp` | Product structure, CSV loading, timing, display helpers, menu, Task 3 notes, and Task 5 summary |

## Build and run

From this folder:

```bash
g++ -std=c++17 -O2 main.cpp -o aad_project
./aad_project
```

On Windows, run the executable from this folder so `data/products.csv` can be found. Or pass a CSV path as the first argument:

```bash
aad_project data/products.csv
```

The CSV contains 100,000 deterministic sample products. At startup, choose an active size: 100, 1,000, 10,000, or 100,000. The benchmark compares both algorithms by price and by expected profit at all four sizes. Sorting displays the complete result for 100 products, and the first and last five rows for larger lists. A menu option verifies Quickselect ranks against a reference sorted sample. The knapsack option uses a separate six-product teaching example with capacity 7 so its complete DP table remains small and easy to explain.

The menu also includes Task 3 complexity notes and a Task 5 evaluation summary.

## Browser GUI

Open `gui/index.html` in a modern browser. It starts with a 100-product demo. Choose **Load products.csv** and select `data/products.csv` to use the full inventory. The page offers sorting, Quickselect, timing comparisons, and a Knapsack table. The GUI is a JavaScript educational companion that uses the same algorithms; the practical-exam implementation remains the C++ program above. No web server or external library is required.

## Choices

- Standard C++17 library only; no external dependencies.
- Product values and CSV format are kept simple and integer-based.
- Ranks start at 1. The median for an even number of products is the average of the two middle prices.
- Sorting is ascending. The kth most profitable product uses descending profit order.
- Timing uses `std::chrono` and one run per size and sort key. Small timing differences are machine-dependent.
- Exactly four headers contain the task algorithms; shared helpers and other analysis are kept in `main.cpp` as requested. The optional HTML companion provides a browser-based visual interface without adding dependencies to the C++ program.

See `report/Project_Report.pdf` for the English technical report, and open `gui/index.html` for the browser interface.
