# 1046. Last Stone Weight

## 1. Problem Understanding

Repeatedly choose the two largest stones `x` and `y`. Smash them; remove both if equal. If `x>y`, insert a stone of weight `x-y`. Return the final stone weight or `0`.

## 2. Example Understanding

`[2,7,4,1,8,1]` repeatedly removes 8 and 7, then 4 and 2, eventually leaves `1`.

## 3. Problem Identification with Pattern Recognition Cheat Sheet

- **Pattern:** repeatedly extract maximum two elements.
- **Recognition:** largest values, merge difference, and heap/multiset.
- **Cheat:** max heap is the direct data structure.

## 4. Different Approaches

1. **Repeated sorting/brute scan:** Find largest values, remove them, and sort again; correct but slower.
2. **Max heap (`lastStoneWeightHeap`):** Build `priority_queue<int>`, remove top twice, and push the difference.
3. **Multiset (`lastStoneWeightMultiset`):** Keep sorted values and remove/insert using reverse iterators.

## 5. Mermaid `flowchart TD`

```mermaid
flowchart TD
    A[Insert stones] --> B[At least 2 stones]
    B -->|Yes| C[Remove largest two]
    C --> D[Are they equal]
    D -->|Yes| E[Both removed]
    D -->|No| F[Push their difference]
    E --> B
    F --> B
    B -->|No| G[Return remaining stone or 0]
```

## 6. Algorithm/Intuition

The heap always exposes the two largest stones, exactly matching the operation. Equal stones remove completely; unequal stones introduce only their positive difference.

## 7. Code Explanation

`lastStoneWeightHeap` copies stones into a max heap. It pops twice, pushes `a-b` only if unequal, and returns the final top or zero.
`lastStoneWeightMultiset` obtains the largest with `prev(end())`, removes it, repeats for the next largest, inserts the difference if needed.

## 8. Dry Run table

| Step            | State/action             |
| --------------- | ------------------------ |
| `[2,7,4,1,8,1]` | Heap contains all values |
| Pop 8,7         | Push 1                   |
| Pop 4,2         | Push 2                   |
| Pop 2,1         | Push 1                   |
| Pop 1,1         | Both removed             |
| result          | 0                        |

## 9. Complexity Analysis

- Heap: **O(n log n)** time for building/operations and **O(n)** space.
- Multiset: **O(n log n)** for repeated insert/erase and **O(n)** space.

## 10. Why This Solution Works

The max heap/multiset makes each required pair available instantly. The positive difference is the only new stone, and it participates correctly in all later operations.

## 11. Common Mistakes & Interview Traps

- Do not use sum or average incorrectly.
- If weights equal, do not push zero.
- Return `0` when no stone remains.
- Preserve the positive difference `larger-smaller`.

## 12. Revision Notes

- Max heap.
- Pop largest twice.
- Push difference only.
- **Marathi quick recall:** दोन मोठे stones टाका; फरक जास्त असेल तर पुन्हा heap मध्ये टाका.

## 13. Similar Problem Recognition

Top-K extraction, merge simulated weights, task scheduler, and heap-based repeated merge problems.

## 14. 3-5 Final Self-Assessment Questions

1. Why is a max heap suitable?
2. What is inserted when stones are unequal?
3. What should be returned for an empty heap?
