#ifndef AAD_TASK5_EVALUATION_H
#define AAD_TASK5_EVALUATION_H

#include <iostream>

namespace aad {

// Task 5: Summarize the choices, trade-offs, and practical limits for the report.
inline void printEvaluationSummary() {
    std::cout << "\nTask 5: Evaluation Summary\n"
              << "Merge Sort guarantees O(n log n) time but uses O(n) extra space.\n"
              << "Randomized QuickSort is fast in typical runs, with an O(n^2) worst case.\n"
              << "Quickselect avoids a full sort when only one ranked product is needed.\n"
              << "Knapsack DP gives an optimal answer, but its O(nW) table can grow with capacity.\n"
              << "Possible improvements: repeat timings, validate CSV input, and reduce DP memory.\n";
}

} // namespace aad

#endif
