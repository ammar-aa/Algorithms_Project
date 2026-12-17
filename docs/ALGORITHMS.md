# Algorithms

This document describes the five implementations included in the project. The complexity bounds below are the standard bounds for the implemented approaches.

## 0–1 Knapsack

Given `n` items, each with profit `p[i]` and weight `w[i]`, and a capacity `W`, choose each item at most once to maximize total profit without exceeding the capacity.

### Dynamic Programming (DP)

The implementation stores the best achievable profit for each capacity in a one-dimensional array. For each item, capacities are processed in descending order so that the current item cannot be selected more than once.

- **Time:** `O(nW)`
- **Auxiliary space:** `O(W)`
- **Type:** Exact algorithm
- **Important detail:** Descending capacity iteration is required for 0–1 Knapsack. Ascending iteration would allow an item to be reused within the same item iteration.

The time bound is pseudo-polynomial because it depends on the numeric capacity `W`.

### Branch and Bound (B&B)

Items are ordered by non-increasing profit-to-weight ratio. The search explores include/exclude decisions and calculates an upper bound using the fractional-knapsack relaxation. A node is pruned when its bound cannot improve the best feasible solution found so far.

- **Worst-case time:** Exponential
- **Space:** Depends on the search frontier/stack used by the implementation
- **Type:** Exact algorithm when it terminates
- **Practical note:** The experiment runner imposes a 10-second process timeout. A timeout means no completed result was returned for that run.

### Greedy 1/2 Approximation

Items are considered in non-increasing profit-to-weight ratio. The implementation compares the feasible density-ordered selection with the best single feasible item and returns the better candidate.

- **Time:** `O(n log n)` for sorting plus a linear scan
- **Type:** Approximation algorithm
- **Guarantee:** The construction is designed as a 1/2-approximation for 0–1 Knapsack.

The approximation guarantee concerns the returned objective relative to the optimum; it does not imply that the algorithm will usually return the exact optimum.

## One-Dimensional Bin Packing

Given item weights and bin capacity `C`, assign every item to a bin without exceeding capacity and minimize the number of bins.

### First Fit (FF)

Items are processed in their original input order. Each item is placed into the first already-opened bin with enough remaining capacity. If no bin can accept it, a new bin is opened.

- **Worst-case time:** `O(n²)` with a linear scan over opened bins
- **Auxiliary space:** `O(n)`
- **Type:** Heuristic

### First Fit Decreasing (FFD)

Items are sorted in non-increasing order and then packed using the First Fit rule.

- **Worst-case time:** `O(n log n + n²)` with the same linear bin scan
- **Auxiliary space:** `O(n)`
- **Type:** Heuristic

The FFD implementation includes sorting as part of its measured algorithmic work.

## Implementation-specific timing boundaries

The C programs use the Windows high-resolution performance counter.

- Knapsack DP: DP computation region.
- Knapsack B&B: sorting and search region.
- Knapsack Greedy: sorting and selection region.
- FF: packing loop.
- FFD: sorting and packing.

Input parsing and file I/O occur outside the timed region. See the paper for the detailed implementation and experimental description.
