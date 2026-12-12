# LeetCode 154 - Find Minimum in Rotated Sorted Array II

## Problem Understanding

Solve Find Minimum in Rotated Sorted Array II. Identify the input state, expected output, and constraints before choosing an algorithm.
**Goal:** Return the requested answer correctly. Primary domain/pattern: **Rotated sorted array/binary search**.

## Example Understanding

[2,2,2,0,1] -> 0
Use the example as input -> state/invariant -> final answer. Marathi hint: invariant kuthe save hoti te lakshat theva.

## Problem Identification with Pattern Recognition Cheat Sheet

**Primary pattern:** Rotated sorted array/binary search
| Pattern | When to spot | Core idea |
| ---------------------------------- | ------------------------------------------------------------------- | ----------------------------------------------- |
| Rotated sorted array/binary search | Ordered, repeated-state, optimum, top-k, graph, or grid requirement | Store minimum information needed for the future |
| Hash/heap/DP/traversal | Membership or repeated subproblem | Use invariant, cache, or top candidate |
**Code approaches:** binary search and linear scan.

## Different Approaches (brute force first when applicable)

- **Baseline/brute force:** scan, enumerate, copy-sort, or use nested loops when first understanding the problem.
- **Implemented approach:** binary search and linear scan.
- The alternate implementations in the C++ file are useful as correctness baselines and as complexity/optimization comparison.

## Mermaid `flowchart TD`

```mermaid
flowchart TD
    A[Read input and constraints] --> B[Recognize Rotated sorted array/binary search]
    B --> C[Initialize state/data structure]
    C --> D[Process each element or state]
    D --> E[Update answer and invariant]
    E --> F[Return final answer]
```

## Algorithm/Intuition

Compare mid with high; move low right or high left, shrink high on ties.
Keep a clear invariant: after every step, all information required for the remaining input is stored correctly.

## Code Explanation

- 154.cpp contains the implemented C++ methods: binary search and linear scan.
- main() constructs test cases and compares implementations where provided.
- State variables represent count, cache, sum, index, queue/stack/heap, or the best answer seen so far.
- Read the method names before reading internals; they describe the selected pattern.

## Dry Run table

| Step         | State/action                                                                               | Result effect                |
| ------------ | ------------------------------------------------------------------------------------------ | ---------------------------- |
| Initialize   | Set answer and helper state                                                                | No result or default result  |
| Process 1    | Apply transition: Compare mid with high; move low right or high left, shrink high on ties. | Update state                 |
| Process next | Reuse prior invariant                                                                      | Answer becomes more complete |
| Finish       | Return stored answer                                                                       | Final result                 |

## Complexity Analysis

**Time/Space:** O(log n) average, O(n) worst; O(1) space

- Count element/cell/edge/string operations.
- Count extra cache, table, heap, set, stack, queue, or copied array.
- Explain average vs worst-case for hash structures or exponential search.

## Why This Solution Works

Ties are the special duplicate case.
Induction: after every processed unit, the stored state is complete and correct. The transition depends only on that state and current input, so it reaches the final result correctly.

## Common Mistakes & Interview Traps

- Empty input, single element, duplicate values, and boundary values.
- 0-based versus 1-based index mistakes.
- Losing the invariant or updating in-place when old state is still needed.
- Marathi reminder: edge-case aadhich tharava, ani invariant spashta sangā.

## Revision Notes

- **Core invariant:** lo < hi and mid-vs-high invariant.
- **Pattern:** Rotated sorted array/binary search
- **Complexity:** O(log n) average, O(n) worst; O(1) space
- **30-second recall:** identify pattern -> define state -> process -> update -> return.

## Similar Problem Recognition

Related areas: Binary search rotated arrays.
Reuse this pattern when the problem asks for the same optimum, order, membership, kth, graph, or grid property.

## 3-5 Final Self-Assessment

1. What invariant does Find Minimum in Rotated Sorted Array II maintain?
2. Why shrink high on ties?
3. What is the time and space complexity of the implemented approach?
4. Which edge case can break the implementation?
5. When should the alternate/brute-force approach be used for verification?
