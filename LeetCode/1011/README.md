# 1011. Capacity To Ship Packages Within D Days

## 1. Problem Understanding

Packages have weights and must be shipped in given array order. Find the minimum ship capacity that carries all packages within at most `D` days.

## 2. Example Understanding

For `[3,2,2,4,1,4]`, `D=3`, capacity `6` works by segments `[3,2]`, `[2,4]`, `[1,4]`; lower capacities require too many days.

## 3. Problem Identification with Pattern Recognition Cheat Sheet

- **Pattern:** Binary search on answer with a monotonic feasibility check.
- **Recognition:** “minimum capacity”, “minimum speed”, or “least largest sum”.
- **Bounds:** low=`max(weight)`, high=`sum(weights)`.

## 4. Different Approaches

1. **Brute force (`shipWithinDaysLinear`):** Test every capacity from max weight through sum and return the first feasible value.
2. **Binary search (`shipWithinDaysBinary`):** Test midpoint capacity and move toward the smallest feasible capacity.

## 5. Mermaid `flowchart TD`

```mermaid
flowchart TD
    A[low=maxWeight high=sumWeights] --> B[mid=(low+high)/2]
    B --> C[Is feasible]
    C -->|Yes| D[Try smaller: high=mid]
    C -->|No| E[Try larger: low=mid+1]
    D --> F[low<high]
    E --> F
    F -->|Yes| B
    F -->|No| G[Return low]
```

## 6. Algorithm/Intuition

Feasibility is monotonic: if capacity works, every larger capacity works. Binary search finds the smallest capacity that still works.

## 7. Code Explanation

`feasible` starts with one day and accumulated load. It increases needed days when a package would exceed capacity. It immediately rejects a package larger than capacity.
`shipWithinDaysBinary` searches `[max_element(weights), accumulate(weights)]`. `shipWithinDaysLinear` tests capacities sequentially and is retained as the brute alternative.

## 8. Dry Run table

| Step                 | State/action              |
| -------------------- | ------------------------- |
| `[3,2,2,4,1,4]`, D=3 | low=4, high=16            |
| Try mid=10           | Segments require <=3 days |
| Try mid=7            | Feasible                  |
| Try mid=5            | Too many days             |
| Try mid=6            | Feasible, minimum found   |

## 9. Complexity Analysis

- Binary search: **O(n log(sum-max))** time, **O(1)** extra space.
- Linear search: in the worst case **O(n(sum-max))** time and **O(1)** extra space.

## 10. Why This Solution Works

For a fixed capacity, greedily filling each day to the limit minimizes needed days. Monotonic feasible/not-feasible values allow binary search for the minimum fixed capacity.

## 11. Common Mistakes & Interview Traps

- Do not set low to 1; a package cannot exceed capacity.
- Do not split packages across days.
- Use a long long sum if constraints may overflow `int`.
- `feasible` starts needed days at 1 even for nonempty weights.

## 12. Revision Notes

- Search bounds: max element to sum.
- Greedy check, then binary search.
- **Marathi quick recall:** कमी capacity काम करणार नाही, जास्त capacity काम करेल — म्हणून binary search.

## 13. Similar Problem Recognition

Split Array Largest Sum, Koko Eating Bananas, minimum eating speed, and minimum time/area capacity problems.

## 14. 3-5 Final Self-Assessment Questions

1. Why is `max(weight)` the lower bound?
2. Why is `sum(weight)` the upper bound?
3. How does `feasible` count the required days?
