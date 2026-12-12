# 460. LFU Cache

> Standalone DSA notes - simple English + Marathi mix.

## 1. Problem Understanding

Implement get and put with minimum frequency eviction; ties are broken by least recent timestamp.

## 2. Example Understanding

Capacity 2: put(1,1), put(2,2), get(1), put(3,3) evicts key 2.

## 3. Problem Identification with Pattern Recognition Cheat Sheet

**Pattern:**
LFU uses frequency, value, and recency/timestamp maps.

## 4. Different Approaches (brute force first where applicable)

Brute: scan all keys for minimum frequency and oldest timestamp. Main code also stores these values and scans for the victim.

## 5. Mermaid flowchart TD

```mermaid
flowchart TD
A[Get/put] --> B{Existing?}
B -->|No| C{Full?}
C -->|Yes| D[Find min freq, oldest]
D --> E[Evict]
C -->|No| F[Insert freq 1]
B -->|Yes| G[Update value/freq/time]
F --> H[Done]
G --> H
```

## 6. Algorithm/Intuition

Frequency is primary; among equal frequencies, last-used time breaks tie.

## 7. Code Explanation

lfuSorted and lfuBucket store Entry with value/frequency/tick. Existing keys increment freq and update tick; full insertion evicts min(freq,tick).

## 8. Dry Run table

| State        | Action         | Result       | Observation                    |
| ------------ | -------------- | ------------ | ------------------------------ |
| put 1, put 2 | both freq 1    | get 1 freq 2 | key 2 oldest tie at that stage |
| put 3        | key 2 min freq | evict 2      | insert 3                       |

## 9. Complexity Analysis

Scan-based implementation: O(n) eviction or update and O(n) space. Bucket implementation can improve to O(1) average eviction.

## 10. Why This Solution Works

Every access updates frequency/timestamp, and eviction chooses the exact minimum pair.

## 11. Common Mistakes & Interview Traps

- Existing put and get both increase frequency. New keys start at 1. Capacity zero has no insertion.

## 12. Revision Notes

- **Remember:**
  Store freq/value/tick; victim = minimum (frequency, timestamp).

## 13. Similar Problem Recognition

**Related ideas:**
LRU cache, frequency bucket cache.

## 14. 3-5 Final Self-Assessment

1. What is the eviction pair?<br>2. Does get increment frequency?<br>3. How are equal frequencies tied?
