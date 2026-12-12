# 518. Coin Change II

> Standalone DSA notes - simple English + Marathi mix.

## 1. Problem Understanding

Count combinations of coins that form amount. Coin order is ignored.

## 2. Example Understanding

amount=5, coins=[1,2,5] => 4 combinations.

## 3. Problem Identification with Pattern Recognition Cheat Sheet

**Pattern:**
Unbounded knapsack / coin combinations DP.

## 4. Different Approaches (brute force first where applicable)

Brute: recursive choice of coin counts by index. Main: 1D DP outer loop coin then inner loop amount ascending.

## 5. Mermaid flowchart TD

```mermaid
flowchart TD
A[dp0=1] --> B[Each coin]
B --> C[Each j coin..amount]
C --> D[dpj += dpj-coin]
D --> E{More j?}
E -->|Yes| C
E -->|No| F{More coin?}
F -->|Yes| B
F -->|No| G[Return dpamount]
```

## 6. Algorithm/Intuition

Outer coin loop ensures each combination is counted once in canonical coin order.

## 7. Code Explanation

change uses dp[0]=1 and processes coin outer, j from coin ascending. changeTable uses a 2D dp and excludes/includes each coin.

## 8. Dry Run table

| State                  | Action                       | Result             | Observation |
| ---------------------- | ---------------------------- | ------------------ | ----------- |
| coins [1,2,5], amount5 | dp after 1: six ways partial | add 2 combinations | add 5       |

## 9. Complexity Analysis

1D: O(amount*n) time and O(amount) space. 2D: O(amount*n) time and O(amount\*n) space.

## 10. Why This Solution Works

Ascending j allows unlimited reuse of the current coin, while outer coin progression prevents duplicate permutations.

## 11. Common Mistakes & Interview Traps

- Loop amount outer then coin inner, which counts permutations. Use descending j only for 0/1 items.

## 12. Revision Notes

- **Remember:**
  Outer coins, inner amount ascending.

## 13. Similar Problem Recognition

**Related ideas:**
0/1 knapsack, unbounded knapsack, combinations sum.

## 14. 3-5 Final Self-Assessment

1. Why coin outer loop?<br>2. Why ascending j?<br>3. How does dp0 affect count?
