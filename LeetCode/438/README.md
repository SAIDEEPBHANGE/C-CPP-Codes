# 438. Find All Anagrams in a String

> Standalone DSA notes - simple English + Marathi mix.

## 1. Problem Understanding

Find every substring of s having the same character counts as p.

## 2. Example Understanding

s=cbaebabacd, p=abc => [0,6].

## 3. Problem Identification with Pattern Recognition Cheat Sheet

**Pattern:** Fixed-size sliding window plus character-frequency arrays.

## 4. Different Approaches (brute force first where applicable)

Brute: sort every substring. Main: frequency arrays and slide one character at a time.

## 5. Mermaid flowchart TD

```mermaid
flowchart TD
    A[Build p and first window] --> B{Equal?}
B -->|Yes| C[Record start]
B -->|No| D[Slide]
C --> D
D --> E[Remove outgoing, add incoming]
E --> B
```

## 6. Algorithm/Intuition

Only the outgoing and incoming characters change as a fixed-size window moves.

## 7. Code Explanation

findAnagrams builds need/have arrays, compares the first window, then removes s[i-m] and adds s[i].

## 8. Dry Run table

| State      | Action        | Result | Observation    |
| ---------- | ------------- | ------ | -------------- |
| cba vs abc | counts differ | slide  | remove c add e |
| abc later  | counts equal  | record | continue       |

## 9. Complexity Analysis

Sliding window: O(n) time and O(26) extra space. Sort-all: O(n\*m log m).

## 10. Why This Solution Works

The window is an anagram exactly when all 26 counts match. Sliding updates preserve every unchanged count.

## 11. Common Mistakes & Interview Traps

- Forget outgoing removal, or scan when p is longer than s.

## 12. Revision Notes

- **Remember:** Two 26-length arrays; fixed-size window.

## 13. Similar Problem Recognition

**Related ideas:** Permutation in string, longest substring patterns.

## 14. 3-5 Final Self-Assessment

1. Which two counts change on slide?<br>2. Why check p.size > s.size?<br>3. Why 26 counts prove anagram?
