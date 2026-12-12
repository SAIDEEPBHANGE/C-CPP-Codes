# 480. Sliding Window Median

> Standalone DSA notes - simple English + Marathi mix.

## 1. Problem Understanding

Return the median of every k-element window in nums.

## 2. Example Understanding

[1,3,-1,-3,5,3,6,7], k=3 => [-1,-1,-3,3,5,6,7].

## 3. Problem Identification with Pattern Recognition Cheat Sheet

**Pattern:**
Two balanced ordered multisets represent lower and upper halves.

## 4. Different Approaches (brute force first where applicable)

Brute: copy and sort every window. Main: left/right multisets with insertion, removal, and rebalancing.

## 5. Mermaid flowchart TD

```mermaid
flowchart TD
A[Insert x left] --> B[Rebalance]
B --> C{i >= k?}
C -->|Yes| D[Erase outgoing]
D --> E[Rebalance]
C -->|No| E
E --> F{i >= k-1?}
F -->|Yes| G[Read median]
F -->|No| A
```

## 6. Algorithm/Intuition

The largest left value and smallest right value expose the median(s).

## 7. Code Explanation

medianSlidingWindow adds x to left, balances, removes i-k, balances, and reads prev(left.end()) or averages with right.begin().

## 8. Dry Run table

| State           | Action       | Result    | Observation             |
| --------------- | ------------ | --------- | ----------------------- |
| [1,3,-1]        | split halves | median -1 | valid odd window        |
| remove 1 add -3 | rebalance    | median -2 | even example may differ |

## 9. Complexity Analysis

O(n log k) time and O(k) extra space. Sorting each window is O(n\*k log k).

## 10. Why This Solution Works

The balance invariant leaves the middle element(s) at the boundary of left/right.

## 11. Common Mistakes & Interview Traps

- Erase left by find first, not by assumption of key presence. Use 2.0 for averaging to avoid integer truncation.

## 12. Revision Notes

- **Remember:**
  left <= right and size difference at most one.

## 13. Similar Problem Recognition

**Related ideas:**
Median from data stream, kth largest sliding window.

## 14. 3-5 Final Self-Assessment

1. What is the left/right invariant?<br>2. How are odd/even medians read?<br>3. Why use multiset?
