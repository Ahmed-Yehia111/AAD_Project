#ifndef AAD_PRODUCT_DISPLAY_H
#define AAD_PRODUCT_DISPLAY_H

#include "product.h"

#include <algorithm>
#include <iostream>
#include <vector>

namespace aad {

inline void printProduct(const Product& product) {
    std::cout << "ID " << product.id << " | " << product.name
              << " | price " << product.price << " | weight " << product.weight
              << " | priority " << product.priority << " | profit " << product.profit << '\n';
}

// Keep large sorted outputs short while showing every row in the 100-item example.
inline void showSortedProducts(const std::vector<Product>& products) {
    const int count = static_cast<int>(products.size());
    if (count <= 100) {
        for (const Product& product : products) printProduct(product);
        return;
    }
    for (int i = 0; i < 5; ++i) printProduct(products[i]);
    std::cout << "... (" << count - 10 << " products omitted) ...\n";
    for (int i = count - 5; i < count; ++i) printProduct(products[i]);
}

} // namespace aad

#endif
