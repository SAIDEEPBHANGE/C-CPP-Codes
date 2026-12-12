# 391. Perfect Rectangle

> Standalone DSA notes — simple English + Marathi mix.

## 1. Problem Understanding

Given axis-aligned rectangles, decide whether they form one exact larger rectangle without gaps or overlaps.

## 2. Example Understanding

Rectangles [1,1,3,3], [3,1,4,2], [3,2,4,4], [1,3,2,4], [2,3,3,4] cover a 3x3 area exactly.

## 3. Problem Identification with Pattern Recognition Cheat Sheet

**Pattern:** Geometry + corner parity. Total area must equal the bounding area, and only the four outer corners may have odd vertex counts.
| Keyword / Signal | Likely pattern |
| ------------------------------------------ | ------------------------ |
| Nested or repeated structure | Stack / recursion |
| Boundary, local minimum, or exact coverage | Heap, geometry, or sweep |
| Need to count/compare states | Hash map or DP |

## 4. Different Approaches (brute force first where applicable)

Brute/sweep alternative: split by unique x boundaries and verify continuous y coverage in every strip. Main approach: count all four corners of every rectangle, compare summed area with the bounding area, then verify odd-count vertices.

## 5. Mermaid `flowchart TD`

```mermaid
flowchart TD
    A[Read rectangles] --> B[Compute area and bounds]
B --> C{Area matches bounds?}
C -->|No| D[false]
C -->|Yes| E[Count vertices]
E --> F{Odd vertices are four outer corners?}
F -->|Yes| G[true]
F -->|No| H[false]
```

## 6. Algorithm/Intuition

Area equality alone allows overlap/gap combinations. Corner parity identifies how shared boundaries are broken: valid shared edges create even vertex counts.

## 7. Code Explanation

`isRectangleCover` counts corner occurrences in a map, compares area, and validates odd vertices. `isRectangleCoverSweep` is an alternate vertical-strip coverage check.

## 8. Dry Run table

| State / input         | Action                    | Result   | Observation            |
| --------------------- | ------------------------- | -------- | ---------------------- |
| Valid five rectangles | Area equals bounding area | Continue | Four odd outer corners |
| Extra [0,0,1,1]       | Area becomes mismatched   | false    | Outer bounds/area fail |

## 9. Complexity Analysis

Vertex approach: `O(n log n)` if a sorted `map` is used, `O(n)` extra space. Sweep alternative: sorting plus approximately `O(n^2)` strip checks.

## 10. Why This Solution Works

A valid tiling shares complete boundary segments, so internal and overlap vertices occur even times; only true bounding corners occur odd times.

## 11. Common Mistakes & Interview Traps

- Do not decide from area only. Do not accept odd interior vertices. Empty input and malformed rectangle should be handled.
- Read constraints and handle empty/small input.
- Do not confuse the comparison state with the returned state.

## 12. Revision Notes

- **Remember:** Area check + odd outer-corner parity. For sweep, each x-strip must be continuously covered.
- Explain the main approach first, then mention the alternate implementation.

## 13. Similar Problem Recognition

**Related ideas:** Rectangle union, coordinate compression, exact tiling, vertical sweep.

## 14. 3-5 Final Self-Assessment

1. Why is area equality necessary but not sufficient?<br>2. What makes a vertex odd in the corner map?<br>3. What does the sweep alternative validate?
