#include "project/recursive_algorithms.h"

#include <stdexcept>
#include <utility>
#include <vector>
#include <cstddef>
#include <string>

//recursion helpers

namespace {
    void requireNonNegative(int n, const char* functionName) {
        if (n < 0) {
            throw std::invalid_argument(std::string(functionName) + " requires a non-negative integer.");
        }
    }

    int binarySearchHelper(const std::vector<int>& array, int target, int left, int right) {
        if (left > right) {
            return -1; // Base case: target not found
        }
        int mid = left + (right - left) / 2;
        if (array[mid] == target) {
            return mid; // Base case: target found
        } else if (array[mid] < target) {
            return binarySearchHelper(array, target, mid + 1, right); // Search in the right half
        } else {
            return binarySearchHelper(array, target, left, mid - 1); // Search in the left half
        }
    }

    int arraySumHelper(const std::vector<int>& array, size_t index) {
        if (index >= array.size()) {
            return 0; // Base case: empty array
        }
        return array[index] + arraySumHelper(array, index + 1); // Recursive case
    }

    void reverseHelper(std::vector<int>& array, size_t left, size_t right) {
        if (left >= right) {
            return; // Base case: no more elements to swap
        }
        std::swap(array[left], array[right]); // Swap the elements
        reverseHelper(array, left + 1, right - 1); // Recur for the remaining elements
    }
}



// TODO: Implement factorial recursively.
// Base case: n == 0 or n == 1.
// Recursive case: n * factorial(n - 1).
int factorial(int n) {
    requireNonNegative(n, "factorial");
    if (n <= 1) {
        return 1; // Base case
    }
    return n * factorial(n - 1); // Recursive case
}

// TODO: Implement an iterative factorial comparison.
int factorialIterative(int n) {
    requireNonNegative(n, "factorialIterative");
    int result = 1;
    for (int i = 2; i <= n; ++i) {
        result *= i;
    }
    return result; 
}

// TODO: Implement fibonacci recursively.
// Base case: fib(0) = 0, fib(1) = 1.
// Recursive case: fib(n) = fib(n - 1) + fib(n - 2).
int fibonacci(int n) {
    requireNonNegative(n, "fibonacci");
    if (n == 0) {
        return 0; // Base case
    } else if (n == 1) {
        return 1; // Base case
    }
    return fibonacci(n - 1) + fibonacci(n - 2); // Recursive case
}

// TODO: Implement iterative fibonacci comparison.
int fibonacciIterative(int n) {
    requireNonNegative(n, "fibonacciIterative");
    if (n == 0) {
        return 0; // Base case
    } else if (n == 1) {
        return 1; // Base case
    }
    int a = 0, b = 1, result = 0;
    for (int i = 2; i <= n; ++i) {
        result = a + b;
        a = b;
        b = result;
    }
    return result;

}

// TODO: Implement recursive binary search on a sorted array.
// Base case: target not found or left > right.
// Recursive case: compare middle element and recurse on the appropriate half.
int binarySearch(const std::vector<int>& array, int target) {
    return binarySearchHelper(array, target, 0, static_cast<int>(array.size() - 1));
}

// TODO: Implement iterative binary search comparison.
int binarySearchIterative(const std::vector<int>& array, int target) {
   int left = 0;
    int right = static_cast<int>(array.size()-1);
    while (left <= right) {
        const int mid = left + (right - left) / 2;
        if (array[mid] == target) {
            return mid; // Target found
        }
        if (target < array[mid]) {
            right = mid - 1; 
        } else {
            left = mid + 1;
        }
    }
    return -1; // Target not found
}

// TODO: Implement recursive array sum.
// Base case: empty array.
// Recursive case: first element + arraySum(rest-of-array).
int arraySum(const std::vector<int>& array) {
    return arraySumHelper(array, 0);
}

// TODO: Implement iterative array sum comparison.
int arraySumIterative(const std::vector<int>& array) {
    int sum = 0;
    for (const int& num : array) {
        sum += num;
    }
    return sum;
}

// TODO: Implement recursive in-place reversal.
// Base case: size <= 1.
// Recursive case: swap first and last elements, then recurse on the remaining middle.
void reverseArray(std::vector<int>& array) {
    if (array.size() <= 1) {
        return; // Base case: no need to reverse
    }
    reverseHelper(array, 0, array.size() - 1);
}

// TODO: Implement iterative reverse comparison.
void reverseArrayIterative(std::vector<int>& array) {
    if (array.size() <= 1) {
        return; // Base case: no need to reverse
    }
    std::size_t left = 0;
    std::size_t right = array.size() - 1;
    while (left < right) {
        std::swap(array[left], array[right]);
        ++left;
        --right;
    }
}
