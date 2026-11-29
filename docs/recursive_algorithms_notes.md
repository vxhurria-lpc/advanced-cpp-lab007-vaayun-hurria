# Recursive Algorithms Laboratory Notes

Students should implement each required function recursively, without using loops in the recursive versions.

## Required Algorithms

1. `factorial(n)`
2. `fibonacci(n)`
3. `binarySearch(array, target)`
4. `arraySum(array)`
5. `reverseArray(array)`

## Expected Design

- Identify and comment on the base case for each implementation.
- Identify and comment on the recursive case for each implementation.
- Use clear parameter names and return values.
- Include validation for invalid or unsupported inputs.
- For comparison, also implement iterative versions.

## Comparison Requirement

For each algorithm where an iterative solution is reasonable, provide a written comparison covering:

- time complexity;
- space complexity;
- number and depth of recursive calls;
- readability and maintainability;
- advantages and disadvantages of recursion;
- stack overflow risk;
- Big-Oh analysis for both recursive and iterative forms.

## Recursive vs. Iterative Comparison

### Overview

| Function | Recursive Big-Oh (time / space) | Iterative Big-Oh (time / space) | Total Recursive Calls | Deepest Stack |
|---        |   ---                         |---                                |---                    |---            |
| factorial     | O(n) / O(n)                | O(n) / O(1)                       | n                     | n         |   
| fibonacci     | O(2^n) / O(n)              | O(n) / O(1)                       | 2·fib(n+1) − 1        | n         |
| binarySearch  | O(log n) / O(log n)        | O(log n) / O(1)                   | ~log₂ n + 1           | ~log₂ n + 1 |
| arraySum      | O(n) / O(n)                | O(n) / O(1)                       | n + 1                 | n + 1      |
| reverseArray  | O(n) / O(n)                | O(n) / O(1)                       | ~n/2                  | ~n/2 |

The pattern in the space column comes from how function calls work. A recursive call that is still waiting on a deeper call keeps its own stack frame alive, so memory grows with the recursion depth. The loop versions only ever hold a handful of variables, so they use constant extra space.

### factorial

The recursive and iterative versions both do n multiplications, so their running time is the same, O(n). They differ in memory. The recursive version builds up n stack frames before it reaches the base case and starts returning, which makes its space O(n). The loop needs just one running product, which is O(1).

The recursive version reads almost exactly like the formula n! = n × (n − 1)!, which makes it easy to trust. The loop is just as short, though. Stack overflow isn't a real concern here, because an `int` can't hold anything past 12!, so the recursion never gets very deep. For real use I would pick the loop, since it does the same job without using the stack.

### fibonacci

This is where the two approaches differ the most. The recursive version calls itself twice every time, and it keeps recalculating values it already found. That leads to O(2^n) time. Calculating fib(30) takes almost 2.7 million calls. The iterative version just walks forward from 0 and 1 while keeping track of the last two numbers. That's O(n) time and O(1) space.

Surprisingly, the recursive version's space is only O(n), not exponential. Even though there are millions of calls in total, only one chain of calls (at most n deep) is on the stack at any moment. So stack overflow isn't the issue. Speed is: the function gets painfully slow well before the stack runs out. This example shows why recursion that repeats work should be rewritten as a loop or sped up with memoization.

### binarySearch

Both versions cut the search range in half on every step, so both run in O(log n) time. The recursive one uses O(log n) stack space and the loop uses O(1), but log n is tiny. Searching a million elements takes only about 21 calls. In practice, this means the recursive version has essentially no chance of overflowing the stack.

Readability is about the same for both. The recursive version needs a helper function to pass the left and right bounds along, while the loop just updates two variables. This is one of the few functions in this lab where I would be comfortable using recursion in real code.

### arraySum

Both versions touch every element once, so they're O(n) time. My recursive version moves an index forward instead of making a smaller copy of the vector each time. Making copies would have pushed it up to O(n²).

The recursion goes one level deeper for every element, so it uses O(n) stack space, while the loop uses O(1). That makes stack overflow a real risk: a big enough array (roughly millions of elements, depending on the machine) could crash the program. The loop is also easier to read here, since it doesn't need a helper or an extra parameter. Recursion is mostly good practice for the "first element plus the rest" idea.

### reverseArray

Each version swaps elements from the two ends, moving inward, for about n/2 swaps. That's O(n) time for both. The recursive version stacks up about n/2 calls, so it uses O(n) space. The loop just moves two indices toward each other and uses O(1).

The two versions are about equally easy to follow. The recursive one makes the "swap the outer pair, then reverse what's left in the middle" idea really obvious. Since the depth grows with the array size, a very large array could still overflow the stack, so the loop is the safer choice for large inputs.

## Advantages and Disadvantages of Recursion

**Advantages**

- The code tends to look like the problem's definition, which makes it easier to check for correctness.
- It fits well with problems that break into smaller versions of themselves, like binary search, trees and divide-and-conquer.
- Writing a base case and a recursive case makes you think about edge cases (empty input, zero, one element) up front.

**Disadvantages**

- Every call takes up stack memory until it returns.
- If the recursion goes too deep, the program can crash with a stack overflow.
- Calling a function costs more than repeating a loop iteration.
- Naive recursion can repeat the same work over and over, as fibonacci shows.
- Recursion over arrays often needs extra helper functions or index parameters.

## Conclusion

Recursion works best when the call depth stays small, like in binary search, or when a problem naturally splits into branches. For simple linear tasks like computing a factorial, summing an array or reversing it, the loop is usually better: it runs in the same Big-Oh time, uses constant space and can't overflow the stack. Writing both versions made it clear to me that recursion is elegant but isn't always the practical choice.