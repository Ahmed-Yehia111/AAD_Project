#ifndef AAD_TASK3_COMPLEXITY_H
#define AAD_TASK3_COMPLEXITY_H

#include <iostream>

namespace aad {

// Task 3: Relate the divide-and-conquer recurrences to the observed timings.
inline void printComplexityAnalysis() {
    std::cout << "\nTask 3: Divide and Conquer Complexity\n"
              << "Merge Sort splits into two halves and merges in linear time.\n"
              << "Recurrence: T(n) = 2T(n/2) + Theta(n); solution: Theta(n log n).\n"
              << "Randomized QuickSort expected time: Theta(n log n); worst case: Theta(n^2).\n"
              << "Compare the measured growth with n log n; timings depend on the machine and input.\n";
}

} // namespace aad

#endif
