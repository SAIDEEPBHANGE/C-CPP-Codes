# LeetCode 199 - Binary Tree Right Side View

## Problem Understanding

Solve Binary Tree Right Side View. Identify the input state, expected output, and constraints before choosing an algorithm.
**Goal:** Return the requested answer correctly. Primary domain/pattern: **Tree level/DFS**.

## Example Understanding

[1,2,3,null,5,null,4] -> [1,3,4]
Use the example as input -> state/invariant -> final answer. Marathi hint: invariant kuthe save hoti te lakshat theva.

## Problem Identification with Pattern Recognition Cheat Sheet

**Primary pattern:** Tree level/DFS
| Pattern | When to spot | Core idea |
| ---------------------- | ------------------------------------------------------------------- | ----------------------------------------------- |
| Tree level/DFS | Ordered, repeated-state, optimum, top-k, graph, or grid requirement | Store minimum information needed for the future |
| Hash/heap/DP/traversal | Membership or repeated subproblem | Use invariant, cache, or top candidate |
**Code approaches:** BFS and right-first DFS.

## Different Approaches (brute force first when applicable)

- **Baseline/brute force:** scan, enumerate, copy-sort, or use nested loops when first understanding the problem.
- **Implemented approach:** BFS and right-first DFS.
- The alternate implementations in the C++ file are useful as correctness baselines and as complexity/optimization comparison.

## Mermaid `flowchart TD`

```mermaid
flowchart TD
    A[Read input and constraints] --> B[Recognize Tree level/DFS]
    B --> C[Initialize state/data structure]
    C --> D[Process each element or state]
    D --> E[Update answer and invariant]
    E --> F[Return final answer]
```

## Algorithm/Intuition

Add each level last node, or record each DFS depth first.
Keep a clear invariant: after every step, all information required for the remaining input is stored correctly.

## Code Explanation

- 199.cpp contains the implemented C++ methods: BFS and right-first DFS.
- main() constructs test cases and compares implementations where provided.
- State variables represent count, cache, sum, index, queue/stack/heap, or the best answer seen so far.
- Read the method names before reading internals; they describe the selected pattern.

## Dry Run table

| Step         | State/action                                                                | Result effect                |
| ------------ | --------------------------------------------------------------------------- | ---------------------------- |
| Initialize   | Set answer and helper state                                                 | No result or default result  |
| Process 1    | Apply transition: Add each level last node, or record each DFS depth first. | Update state                 |
| Process next | Reuse prior invariant                                                       | Answer becomes more complete |
| Finish       | Return stored answer                                                        | Final result                 |

## Complexity Analysis

**Time/Space:** O(n); O(w) or O(h)

- Count element/cell/edge/string operations.
- Count extra cache, table, heap, set, stack, queue, or copied array.
- Explain average vs worst-case for hash structures or exponential search.

## Why This Solution Works

Depth 0..h is seen once.
Induction: after every processed unit, the stored state is complete and correct. The transition depends only on that state and current input, so it reaches the final result correctly.

## Common Mistakes & Interview Traps

- Empty input, single element, duplicate values, and boundary values.
- 0-based versus 1-based index mistakes.
- Losing the invariant or updating in-place when old state is still needed.
- Marathi reminder: edge-case aadhich tharava, ani invariant spashta sangā.

## Revision Notes

- **Core invariant:** Rightmost node per depth.
- **Pattern:** Tree level/DFS
- **Complexity:** O(n); O(w) or O(h)
- **30-second recall:** identify pattern -> define state -> process -> update -> return.

## Similar Problem Recognition

Related areas: Level-order/left view.
Reuse this pattern when the problem asks for the same optimum, order, membership, kth, graph, or grid property.

## 3-5 Final Self-Assessment

1. What invariant does Binary Tree Right Side View maintain?
2. Why right-first DFS?
3. What is the time and space complexity of the implemented approach?
4. Which edge case can break the implementation?
5. When should the alternate/brute-force approach be used for verification?
