# 435. Non-overlapping Intervals

> Standalone DSA notes - simple English + Marathi mix.

## 1. Problem Understanding

Remove the minimum intervals so remaining intervals do not overlap.

## 2. Example Understanding

[1,2],[2,3],[3,4],[1,3] allows one of [1,2],[2,3],[3,4].

## 3. Problem Identification with Pattern Recognition Cheat Sheet

**Pattern:** Greedy interval scheduling: sort by end time.

## 4. Different Approaches (brute force first where applicable)

Brute DP: longest compatible interval sequence. Main greedy: sort by end and keep earliest ending interval.

## 5. Mermaid flowchart TD

```mermaid
flowchart TD
    A[Sort end] --> B[Keep first]
B --> C{Next start >= end?}
C -->|Yes| D[Keep and update end]
C -->|No| E[Skip]
D --> C
E --> C
```

## 6. Algorithm/Intuition

Earliest finishing interval leaves maximum room for future intervals.

## 7. Code Explanation

eraseOverlapIntervals sorts by end, updates end for compatible intervals, and returns n-kept. eraseOverlapIntervalsDP gives the longest compatible subsequence.

## 8. Dry Run table

| State             | Action     | Result | Observation      |
| ----------------- | ---------- | ------ | ---------------- |
| [1,2],[1,3],[2,3] | Keep [1,2] | end=2  | Skip [1,3]       |
| [3,4]             | start 3>=2 | keep   | answer 1 removed |

## 9. Complexity Analysis

Greedy: O(n log n) sorting and O(n) scan. DP: O(n^2) after sorting.

## 10. Why This Solution Works

Replacing a later-ending choice with an earlier-ending compatible interval never wastes less room.

## 11. Common Mistakes & Interview Traps

- Sort by start in this algorithm. [1,2] and [2,3] are touching, not overlapping.

## 12. Revision Notes

- **Remember:** Sort by end ascending; keep start >= current end.

## 13. Similar Problem Recognition

**Related ideas:** Meeting rooms, merge intervals.

## 14. 3-5 Final Self-Assessment

1. Why sort by end?<br>2. Are touching intervals overlapping?<br>3. Why is earliest end optimal?
