# 494. Target Sum

> Standalone DSA notes - simple English + Marathi mix.

## 1. Problem Understanding

Choose + or - before each number to equal target.

## 2. Example Understanding

[1,1,1,1,1], target=3 has 5 ways.

## 3. Problem Identification with Pattern Recognition Cheat Sheet

**Pattern:**
Subset sum transformed from sum(positive)-sum(negative)=target.

## 4. Different Approaches (brute force first where applicable)

Brute: recursive plus/minus choices. Main: 1D 0/1 DP on need=(sum+target)/2.

## 5. Mermaid flowchart TD

```mermaid
flowchart TD
A[sum nums] --> B{Parity/range valid?}
B -->|No| C[Return 0]
B -->|Yes| D[need=(sum+target)/2]
D --> E[dp0=1]
E --> F[Update descending]
F --> G[Return dp[need]]
```

## 6. Algorithm/Intuition

Every assignment has a positive subset; its sum is fixed by target and total sum.

## 7. Code Explanation

findTargetSumWays checks parity and range, sets dp0, then updates descending j. Memo DFS checks both sign choices.

## 8. Dry Run table

| State         | Action        | Result | Observation |
| ------------- | ------------- | ------ | ----------- |
| [1,1,1,1,1],3 | sum=5, need=4 | dp4=5  | answer 5    |
| [1],2         | target>sum    | 0      | reject      |

## 9. Complexity Analysis

DP: O(n*need), O(need) space. Memo DFS: O(n*sum) states.

## 10. Why This Solution Works

Each positive subset uniquely determines one assignment, and descending DP ensures each number is used once.

## 11. Common Mistakes & Interview Traps

- Check parity and out-of-range target. Descending j is essential.

## 12. Revision Notes

- **Remember:**
  need=(sum+target)/2; 1D DP descending.

## 13. Similar Problem Recognition

**Related ideas:**
Subset sum, partition difference.

## 14. 3-5 Final Self-Assessment

1. How is need derived?<br>2. Why descending j?<br>3. When is there zero ways?
