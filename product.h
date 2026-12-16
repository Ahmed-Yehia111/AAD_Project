#ifndef AAD_PRODUCT_H
#define AAD_PRODUCT_H

#include <string>

namespace aad {

struct Product {
    int id;
    std::string name;
    int price;
    int weight;
    int priority;
    int profit;
};

} // namespace aad

#endif
