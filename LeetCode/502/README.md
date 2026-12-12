# 502. IPO

> Standalone DSA notes - simple English + Marathi mix.

## 1. Problem Understanding

Choose at most k projects to maximize final capital; a project is available only when its capital requirement <= current capital.

## 2. Example Understanding

k=2,w=0,profits=[1,2,3],capital=[0,1,1] => start project 0, then 2 or 3 for final 5.

## 3. Problem Identification with Pattern Recognition Cheat Sheet

**Pattern:**
Greedy with sorted capital and max-heap of available profits.

## 4. Different Approaches (brute force first where applicable)

Brute: repeatedly scan every unused project and choose the highest profit affordable. Main: sort projects by capital and push all affordable profits into a max-heap.

## 5. Mermaid flowchart TD

```mermaid
flowchart TD
A[Sort projects capital] --> B[Push affordable profits]
B --> C{Heap empty?}
C -->|Yes| D[Stop]
C -->|No| E[Take max profit]
E --> F[Add profit to capital]
F --> G{k steps done?}
G -->|No| B
G -->|Yes| D
```

## 6. Algorithm/Intuition

At every step, choose the highest profit among projects affordable now; no future affordability benefit from waiting.

## 7. Code Explanation

findMaximizedCapital sorts (capital,profit), advances the pointer while capital <= w, pushes profits, pops max, and repeats k times.

## 8. Dry Run table

| State    | Action                         | Result    | Observation |
| -------- | ------------------------------ | --------- | ----------- |
| w=0      | project cap0 profit1 available | take 1    | w=1         |
| now cap1 | push profits2/3                | take max3 | w=4         |

## 9. Complexity Analysis

O(n log n + k log n) time and O(n) heap space.

## 10. Why This Solution Works

Available project sets only grow as capital increases, and the heap always gives the maximum current gain.

## 11. Common Mistakes & Interview Traps

- Do not sort by profit only. Do not repeatedly add already used projects.

## 12. Revision Notes

- **Remember:**
  Sort by capital; max-heap stores affordable profits.

## 13. Similar Problem Recognition

**Related ideas:**
Dijkstra-style availability, greedy scheduling, maximum capital.

## 14. 3-5 Final Self-Assessment

1. Why sort projects by capital?<br>2. Why max-heap profits?<br>3. What stops the loop early?
