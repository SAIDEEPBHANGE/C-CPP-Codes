# 496. Next Greater Element I

> Standalone DSA notes - simple English + Marathi mix.

## 1. Problem Understanding

For every nums1 value, find its next greater value to the right in nums2, or -1.

## 2. Example Understanding

nums1=[4,1,2], nums2=[1,3,4,2] => [-1,3,-1].

## 3. Problem Identification with Pattern Recognition Cheat Sheet

**Pattern:**
Monotonic decreasing stack plus resolved-next map.

## 4. Different Approaches (brute force first where applicable)

Brute: locate x in nums2 and scan right. Main: stack pops smaller unresolved values when a larger current arrives.

## 5. Mermaid flowchart TD

```mermaid
flowchart TD
A[Scan nums2] --> B[Current x]
B --> C{top < x?}
C -->|Yes| D[Map top=x,pop]
C -->|No| E[Push x]
D --> C
E --> B
B -->|Done| F[Remaining=-1]
```

## 6. Algorithm/Intuition

The current larger value is the first unresolved greater value to the right.

## 7. Code Explanation

nextGreaterElement locates x and scans right. nextGreaterElementMonotonic maps popped smaller tops to current x, then defaults unresolved values to -1.

## 8. Dry Run table

| State        | Action          | Result          | Observation  |
| ------------ | --------------- | --------------- | ------------ |
| [1,3,4,2]    | 1 resolved by 3 | 3 resolved by 4 | 2 unresolved |
| nums1 lookup | 4 -1,1 3,2 -1   | answer          | -1 fallback  |

## 9. Complexity Analysis

Monotonic: O(m+n1) time and O(m) space. Brute: O(m\*n1) worst case.

## 10. Why This Solution Works

Every pop happens because current x is the first greater value; no larger candidate to the right can be hidden earlier.

## 11. Common Mistakes & Interview Traps

- Do not leave unresolved values mapped. Process stack only when top is smaller than current.

## 12. Revision Notes

- **Remember:**
  Decreasing stack: current resolves smaller tops.

## 13. Similar Problem Recognition

**Related ideas:**
Next greater II, next smaller, daily temperatures.

## 14. 3-5 Final Self-Assessment

1. When is a top resolved?<br>2. Why default to -1?<br>3. Which pass builds the answer map?
