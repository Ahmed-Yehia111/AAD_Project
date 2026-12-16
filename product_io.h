#ifndef AAD_PRODUCT_IO_H
#define AAD_PRODUCT_IO_H

#include "product.h"

#include <fstream>
#include <sstream>
#include <string>
#include <vector>

namespace aad {

// Reads the project's simple comma-separated product file.
inline std::vector<Product> loadProducts(const std::string& filename) {
    std::ifstream file(filename);
    std::vector<Product> products;
    std::string line;
    std::getline(file, line); // Skip the CSV column names.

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

} // namespace aad

#endif
