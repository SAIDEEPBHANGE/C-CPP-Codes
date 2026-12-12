# 432. All O`one Data Structure

> Standalone DSA notes - simple English + Marathi mix.

## 1. Problem Understanding

Support inc, dec, get maximum and get minimum for string keys efficiently.

## 2. Example Understanding

+hello twice, +world, -hello, min, max move keys among frequency levels.

## 3. Problem Identification with Pattern Recognition Cheat Sheet

**Pattern:** Frequency buckets. A count map plus map of frequency to key sets.

## 4. Different Approaches (brute force first where applicable)

Brute alternative: scan all keys for min/max. Main approach: cnt[key] plus buckets[frequency].

## 5. Mermaid flowchart TD

```mermaid
flowchart TD
    A[Operation] --> B{Increment/decrement?}
B -->|Yes| C[Move key bucket]
B -->|No| D[Find first/last bucket]
D --> E[Return key]
```

## 6. Algorithm/Intuition

Count buckets keep keys grouped by exact frequency, so boundary buckets give min and max.

## 7. Code Explanation

allOneBucket removes a changed key from its old frequency set and inserts it into the new set. Zero-frequency keys are erased. min uses first, max uses last.

## 8. Dry Run table

| State        | Action       | Result            | Observation  |
| ------------ | ------------ | ----------------- | ------------ |
| +hello twice | 1 to 2       | hello in bucket 2 | max possible |
| -world       | remove world | next bucket       | min possible |

## 9. Complexity Analysis

Each update is O(log F); min/max scan bucket boundaries. A brute scan is O(number of keys) per query.

## 10. Why This Solution Works

A key belongs to exactly one positive bucket equal to its count, so moving it after each update keeps all queries exact.

## 11. Common Mistakes & Interview Traps

- Remove old bucket entries, erase zero counts, and handle empty queries.

## 12. Revision Notes

- **Remember:** Count map + frequency-to-key-set map.

## 13. Similar Problem Recognition

**Related ideas:** LFU cache, frequency stack.

## 14. 3-5 Final Self-Assessment

1. Why move a key between buckets?<br>2. How are empty buckets avoided?<br>3. What does dec at zero do?
