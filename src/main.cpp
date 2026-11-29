#include "project/recursive_algorithms.h"

#include <iostream>
#include <vector>

namespace {

void printArray(const std::vector<int>& array) {
    std::cout << "[";
    for (std::size_t i = 0; i < array.size(); ++i) {
        std::cout << array[i] << (i + 1 < array.size() ? ", " : "");
    }
    std::cout << "]\n";
}

}  // namespace

int main() {
    std::cout << "factorial(5)            = " << factorial(5) << "\n";
    std::cout << "factorialIterative(5)   = " << factorialIterative(5) << "\n";

    std::cout << "fibonacci(10)           = " << fibonacci(10) << "\n";
    std::cout << "fibonacciIterative(10)  = " << fibonacciIterative(10) << "\n";

    const std::vector<int> sorted{1, 3, 5, 7, 9, 11};
    std::cout << "binarySearch(7)         = " << binarySearch(sorted, 7) << "\n";
    std::cout << "binarySearch(4)         = " << binarySearch(sorted, 4) << " (not found)\n";

    std::cout << "arraySum                = " << arraySum(sorted) << "\n";
    std::cout << "arraySumIterative       = " << arraySumIterative(sorted) << "\n";

    std::vector<int> values{1, 2, 3, 4, 5};
    reverseArray(values);
    std::cout << "reverseArray            = ";
    printArray(values);

    return 0;
}