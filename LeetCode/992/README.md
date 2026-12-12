# 992. Subarrays with K Different Integers

## 1. Problem Understanding

Count contiguous subarrays that contain exactly `k` distinct integers.

## 2. Example Understanding

For `[1,2,1,2,3]` and `k=2`, subarrays with exactly two distinct values total `7`.

## 3. Problem Identification with Pattern Recognition Cheat Sheet

- **Pattern:** Exactly K = at-most(K) − at-most(K−1).
- **Recognition:** “Exactly K distinct” or “subarray with K different” strongly suggests two sliding-window counts.
- **Key invariant:** the window contains no more than `k` distinct values.

## 4. Different Approaches

1. **Brute force:** Enumerate every left/right subarray and count distinct values. Usually O(n²) or worse.
2. **Sliding window (`atMost`):** Use `unordered_map` frequencies and count every valid subarray.
3. **Fixed-array sliding window (`atMostFast`):** Map value `x` to `x+100000` in a 200001 array to avoid hash overhead.

## 5. Mermaid `flowchart TD`

```mermaid
flowchart TD
    A[Add right element] --> B[Update distinct count]
    B --> C[Distinct greater than K]
    C -->|Yes| D[Remove left elements]
    C -->|No| E[Count subarrays ending at right]
    D --> B
    E --> F[atMost K minus atMost K-1]
```

## 6. Algorithm/Intuition

`atMost(k)` is easy with a sliding window. `atMost(k)-atMost(k-1)` removes subarrays having ≤k−1 values and leaves exactly k.

## 7. Code Explanation

`atMost` adds `nums[right]`, increments `distinct` if its frequency becomes 1, shrinks `left` while distinct>K, then adds `right-left+1`.
`atMostFast` performs the same actions with `freq[nums[right]+100000]`. `subarraysWithKDistinctA/B` call at-most for `k` and `k-1`.

## 8. Dry Run table

| Step               | State/action                      |
| ------------------ | --------------------------------- |
| `[1,2,1,2,3]`, k=2 | Count atMost(2)                   |
| Add right 1,2      | Valid subarrays added             |
| window exceeds 2   | Move left while needed            |
| count atMost(1)    | Count subarrays with <=1 distinct |
| subtract           | Exactly-2 result                  |

## 9. Complexity Analysis

Both sliding-window implementations take **O(n)** time and **O(k)** window-map space. `atMostFast` additionally uses fixed **O(200001)** array space.

## 10. Why This Solution Works

For a fixed right, every subarray `[left,right] ... [right,right]` is counted by `right-left+1`. The subtraction separates exactly-k subarrays from those with fewer than k values.

## 11. Common Mistakes & Interview Traps

- Do not return `atMost(k)` alone; it counts at most k.
- Handle `k-1=-1` by returning zero.
- Remove the frequency entry when a removed value reaches zero.
- Sliding window shrinks with the left pointer while distinct>K.

## 12. Revision Notes

- `exact(k)=atMost(k)-atMost(k-1)`.
- Shrink left; add `right-left+1`.
- **Marathi quick recall:** Exact K = at most K minus at most K-1.

## 13. Similar Problem Recognition

Subarrays with at most K distinct, Fruit Into Baskets, longest substring with at most K distinct.

## 14. 3-5 Final Self-Assessment Questions

1. Why does subtraction yield exactly K?
2. What is counted by `right-left+1`?
3. When should `distinct` be decreased?
