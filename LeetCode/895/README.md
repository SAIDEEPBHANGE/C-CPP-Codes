# 895. Maximum Frequency Stack

## 1. Problem Understanding

`FreqStack` supports `push(value)` and `pop()`. `pop()` removes the value that has the greatest frequency. If several values share the maximum frequency, remove the one pushed most recently.

## 2. Example Understanding

Push `5,7,5,7,4,5`. Frequencies are 5:3, 7:2, 4:1. Pop returns `5`. After removing it, 7 and 5 are both frequency 2, but 7 was pushed more recently, so it returns next.

## 3. Problem Identification with Pattern Recognition Cheat Sheet

- **Pattern:** Frequency counting plus a stack for every frequency.
- **Recognition:** “Most frequent”, “ties favor latest”, or “frequency-based pop” usually suggests buckets.
- **Key invariant:** bucket `f` contains values whose current frequency is `f`, in push/LIFO order.

## 4. Different Approaches

1. **Brute force:** Search the entire pushed history on every pop, find maximum frequency, and choose the latest matching value. It is correct but O(n) per pop.
2. **Bucket stacks (code `pushA/popA`):** `freqA[value]` stores each frequency. `stacksA[f]` stores values at frequency `f`; `maxFreqA` tracks the highest occupied frequency.
3. **Ordered frequency map (code `pushB/popB`):** `freqB` counts values while `stacksB[f]` is a vector of values. `rbegin()` finds the highest frequency key.

## 5. Mermaid `flowchart TD`

```mermaid
flowchart TD
    A[Push value] --> B[Increment frequency]
    B --> C[Append value to frequency bucket]
    C --> D[Update max frequency]
    E[Pop] --> F[Read top of max-frequency bucket]
    F --> G[Decrease value frequency]
    G --> H[Remove empty top bucket]
```

## 6. Algorithm/Intuition

Promoting a value to the next frequency moves it into a newer stack bucket. The top of the highest bucket is both maximally frequent and latest among that frequency.

## 7. Code Explanation

`pushA` increments `freqA[value]`, resizes `stacksA` if needed, appends the value to bucket `f`, and updates `maxFreqA`. `popA` removes the bucket top, decrements the value frequency, and lowers `maxFreqA` when the highest bucket empties.
`pushB` appends by frequency in `stacksB`. `popB` finds the largest key with `rbegin()`, removes the back element, erases the key if empty, and decrements the value frequency.

## 8. Dry Run table

| Step   | State/action                                  |
| ------ | --------------------------------------------- |
| Push 5 | freq 5=1; bucket1=[5]                         |
| Push 7 | freq 7=1; bucket1=[5,7]                       |
| Push 5 | freq 5=2; bucket2=[5]; maxFreq=2              |
| Push 7 | freq 7=2; bucket2=[5,7]                       |
| Push 4 | bucket1=[5,7,4]                               |
| Push 5 | bucket3=[5]; maxFreq=3                        |
| Pop    | removes 5; bucket3 empties; maxFreq becomes 2 |

## 9. Complexity Analysis

- Bucket vector push/pop: **O(1)** amortized time; **O(n)** space.
- Ordered-map implementation: push/pop involve ordered-map operations, typically **O(log n)** and **O(n)** space.

## 10. Why This Solution Works

Every push is recorded in its current frequency bucket. Every pop reads the highest bucket, so frequency priority is exact. The stack inside a bucket preserves insertion/LIFO order for tied frequencies.

## 11. Common Mistakes & Interview Traps

- Do not pop from the original insertion stack alone.
- Always decrement frequency after removing a value.
- Decrement `maxFreq` when its bucket becomes empty.
- Do not erase the wrong frequency bucket in the map implementation.

## 12. Revision Notes

- Frequency map + stack-per-frequency.
- `maxFreq` gives O(1) access to the highest occupied bucket.
- **Marathi quick recall:** जास्तीत जास्त frequency, समान frequency मध्ये सर्वात नवीन value.

## 13. Similar Problem Recognition

LFU cache, frequency stack variants, cache eviction, and any “highest count, newest tie” operation.

## 14. 3-5 Final Self-Assessment Questions

1. Why can a value move between frequency buckets?
2. Why does the top of the bucket preserve the latest value?
3. What happens to `maxFreq` after the highest bucket empties?
