# 394. Decode String

> Standalone DSA notes — simple English + Marathi mix.

## 1. Problem Understanding

Expand nested encoded strings such as `k[encoded]`, where `k` is an integer and brackets may nest.

## 2. Example Understanding

`3[a]` becomes `aaa`; `3[a2[c]]` becomes `accaccacc`; `10[a]` becomes ten `a` characters.

## 3. Problem Identification with Pattern Recognition Cheat Sheet

**Pattern:** Nested parsing. The nearest closing bracket completes the nearest bracket expression; use recursion or a pair of stacks.
| Keyword / Signal | Likely pattern |
| ------------------------------------------ | ------------------------ |
| Nested or repeated structure | Stack / recursion |
| Boundary, local minimum, or exact coverage | Heap, geometry, or sweep |
| Need to count/compare states | Hash map or DP |

## 4. Different Approaches (brute force first where applicable)

Brute-force idea: repeatedly search for the deepest `[...]`, decode it, and replace it in the string. Main approaches: recursive parsing and number/string stacks.

## 5. Mermaid `flowchart TD`

```mermaid
flowchart TD
    A[i points at text] --> B{Digit?}
B -->|Yes| C[Read number]
C --> D[Parse after '[' recursively]
D --> E[Repeat inner string]
B -->|No| F[Append letter]
E --> G{More text?}
F --> G
G -->|Yes| B
G -->|No| H[Return]
```

## 6. Algorithm/Intuition

The innermost block can be decoded immediately. Outer code waits for that result, so both recursion and stack popping naturally follow nesting.

## 7. Code Explanation

`decodeString` uses `parse(i)`: letters are appended, digits are read, a nested parse handles the bracket body, and the body is repeated. `decodeStringStack` keeps counts and partial strings, then collapses one pair at `]`.

## 8. Dry Run table

| State / input | Action                 | Result          | Observation         |
| ------------- | ---------------------- | --------------- | ------------------- |
| 3[a2[c]]      | Read 3 and parse inner | 2[c] becomes cc | Outer acc, repeat 3 |
| abc           | Append letters         | abc             | No bracket          |

## 9. Complexity Analysis

Time: `O(n + output length)` to produce the final text. Recursion/stack auxiliary space is `O(n)` in the deepest nesting.

## 10. Why This Solution Works

Inner text is fully built before an outer repeat, so nested blocks expand in the correct order and no outer text is lost.

## 11. Common Mistakes & Interview Traps

- Forget to consume `[` or `]`. Read only one digit. Append the nested result outside the repeat block.
- Read constraints and handle empty/small input.
- Do not confuse the comparison state with the returned state.

## 12. Revision Notes

- **Remember:** Recursive parser or two stacks. Store repeat count and partial string. Handle multi-digit counts.
- Explain the main approach first, then mention the alternate implementation.

## 13. Similar Problem Recognition

**Related ideas:** Basic calculator, valid parentheses, nested list decoding.

## 14. 3-5 Final Self-Assessment

1. Why is recursion natural for nested brackets?<br>2. When are the two stacks popped?<br>3. How are multi-digit counts read?
