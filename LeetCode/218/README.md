# LeetCode 218 - The Skyline Problem

## Problem Understanding

Solve The Skyline Problem. Identify the input state, expected output, and constraints before choosing an algorithm.
**Goal:** Return the requested answer correctly. Primary domain/pattern: **Sweep line/heap**.

## Example Understanding

building list -> skyline
Use the example as input -> state/invariant -> final answer. Marathi hint: invariant kuthe save hoti te lakshat theva.

## Problem Identification with Pattern Recognition Cheat Sheet

**Primary pattern:** Sweep line/heap
| Pattern | When to spot | Core idea |
| ---------------------- | ------------------------------------------------------------------- | ----------------------------------------------- |
| Sweep line/heap | Ordered, repeated-state, optimum, top-k, graph, or grid requirement | Store minimum information needed for the future |
| Hash/heap/DP/traversal | Membership or repeated subproblem | Use invariant, cache, or top candidate |
**Code approaches:** event multiset and heap.

## Different Approaches (brute force first when applicable)

- **Baseline/brute force:** scan, enumerate, copy-sort, or use nested loops when first understanding the problem.
- **Implemented approach:** event multiset and heap.
- The alternate implementations in the C++ file are useful as correctness baselines and as complexity/optimization comparison.

## Mermaid `flowchart TD`

```mermaid
flowchart TD
    A[Read input and constraints] --> B[Recognize Sweep line/heap]
    B --> C[Initialize state/data structure]
    C --> D[Process each element or state]
    D --> E[Update answer and invariant]
    E --> F[Return final answer]
```

## Algorithm/Intuition

Add starts/remove ends and emit height changes.
Keep a clear invariant: after every step, all information required for the remaining input is stored correctly.

## Code Explanation

- 218.cpp contains the implemented C++ methods: event multiset and heap.
- main() constructs test cases and compares implementations where provided.
- State variables represent count, cache, sum, index, queue/stack/heap, or the best answer seen so far.
- Read the method names before reading internals; they describe the selected pattern.

## Dry Run table

| Step         | State/action                                                      | Result effect                |
| ------------ | ----------------------------------------------------------------- | ---------------------------- |
| Initialize   | Set answer and helper state                                       | No result or default result  |
| Process 1    | Apply transition: Add starts/remove ends and emit height changes. | Update state                 |
| Process next | Reuse prior invariant                                             | Answer becomes more complete |
| Finish       | Return stored answer                                              | Final result                 |

## Complexity Analysis

**Time/Space:** O(n log n), O(n)

- Count element/cell/edge/string operations.
- Count extra cache, table, heap, set, stack, queue, or copied array.
- Explain average vs worst-case for hash structures or exponential search.

## Why This Solution Works

Only coordinates change silhouette.
Induction: after every processed unit, the stored state is complete and correct. The transition depends only on that state and current input, so it reaches the final result correctly.

## Common Mistakes & Interview Traps

- Empty input, single element, duplicate values, and boundary values.
- 0-based versus 1-based index mistakes.
- Losing the invariant or updating in-place when old state is still needed.
- Marathi reminder: edge-case aadhich tharava, ani invariant spashta sangā.

## Revision Notes

- **Core invariant:** Live maximum height.
- **Pattern:** Sweep line/heap
- **Complexity:** O(n log n), O(n)
- **30-second recall:** identify pattern -> define state -> process -> update -> return.

## Similar Problem Recognition

Related areas: Meeting room sweep.
Reuse this pattern when the problem asks for the same optimum, order, membership, kth, graph, or grid property.

## 3-5 Final Self-Assessment

1. What invariant does The Skyline Problem maintain?
2. Why process same-x together?
3. What is the time and space complexity of the implemented approach?
4. Which edge case can break the implementation?
5. When should the alternate/brute-force approach be used for verification?
