# 407. Trapping Rain Water II

> Standalone DSA notes — simple English + Marathi mix.

## 1. Problem Understanding

Given a 2D height map, return trapped water units after rain. Water can escape from every boundary.

## 2. Example Understanding

In a 3x6 map, lower inner cells are enclosed by higher boundary walls. Each cell traps `effective wall height - cell height`.

## 3. Problem Identification with Pattern Recognition Cheat Sheet

**Pattern:** 2D border flooding with a min-heap. Use the lowest reachable boundary as the first water level.
| Keyword / Signal | Likely pattern |
| ------------------------------------------ | ------------------------ |
| Nested or repeated structure | Stack / recursion |
| Boundary, local minimum, or exact coverage | Heap, geometry, or sweep |
| Need to count/compare states | Hash map or DP |

## 4. Different Approaches (brute force first where applicable)

Brute/level alternative: at every water level, BFS from boundary cells and count enclosed low cells. Main approach: put every boundary cell in a min-heap and expand inward.

## 5. Mermaid `flowchart TD`

```mermaid
flowchart TD
    A[Push boundaries] --> B[Pop minimum height]
B --> C[Visit 4 neighbors]
C --> D{Neighbor lower?}
D -->|Yes| E[Add difference]
D -->|No| F[No trap]
E --> G[Push effective height]
F --> G
G --> H{Heap empty?}
H -->|No| B
H -->|Yes| I[Return answer]
```

## 6. Algorithm/Intuition

A cell can be trapped only if all routes out cross a wall at least as high as it. Heap order processes the lowest available boundary before higher ones.

## 7. Code Explanation

`trapRainWater` pushes all boundary cells and marks them visited. For each popped height, it checks four neighbors, adds `h - neighborHeight`, and pushes `max(h, neighborHeight)`.

## 8. Dry Run table

| State / input     | Action              | Result         | Observation                        |
| ----------------- | ------------------- | -------------- | ---------------------------------- |
| Border height 1   | Pop lowest boundary | Lower neighbor | Trap difference, effective level 1 |
| Higher neighbor 4 | No lower trap       | Continue       | Use height 4                       |

## 9. Complexity Analysis

Heap approach: `O(mn log(mn))` time and `O(mn)` space. Level-BFS can be `O(Hmn)`, where `H` is the height range.

## 10. Why This Solution Works

The heap expands from the strongest low escape boundary. Once a lower neighbor is reached, the effective height is enough to compute trapped water exactly.

## 11. Common Mistakes & Interview Traps

- Do not start only from interior cells. Mark neighbors visited. Do not use the raw neighbor height instead of the propagated effective height.
- Read constraints and handle empty/small input.
- Do not confuse the comparison state with the returned state.

## 12. Revision Notes

- **Remember:** Boundary heap + effective wall level. Water = max(0, effective level - current height).
- Explain the main approach first, then mention the alternate implementation.

## 13. Similar Problem Recognition

**Related ideas:** Trapping Rain Water I, 2D flood fill, shortest path with barriers.

## 14. 3-5 Final Self-Assessment

1. Why are boundaries inserted initially?<br>2. What does the effective pushed height mean?<br>3. Why is a heap better than fixed water levels?
