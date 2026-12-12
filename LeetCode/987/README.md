# 987. Vertical Order Traversal of a Binary Tree

## 1. Problem Understanding

Output nodes in vertical columns. The root column is `0`; left children decrease it by 1 and right children increase it by 1. Nodes in a column are ordered by row, and nodes sharing row and column by value.

## 2. Example Understanding

For root `3`, left `9`, right `20`, and right children `15,7`, the result is columns `[9]`, `[3,15]`, `[20]`, `[7]` after applying the coordinate and tie-breaking rules.

## 3. Problem Identification with Pattern Recognition Cheat Sheet

- **Pattern:** Tree coordinates plus sorting.
- **Recognition:** Vertical/horizontal distance, row/column grouping, or same-position tie-breaking.
- **Cheat:** key `(column,row,value)`.

## 4. Different Approaches

1. **Brute force:** For each column, repeatedly scan/search the tree for matching nodes. Correct but does extra work.
2. **DFS (`verticalTraversalDFS`):** Assign `(row,column)` recursively and store `(row,value,column)` in a column map.
3. **BFS (`verticalTraversalBFS`):** Store `(node,column,row)` in a queue and collect `(row,value)` for sorting.

## 5. Mermaid `flowchart TD`

```mermaid
flowchart TD
    A[Root: column0 row0] --> B[Store node]
    B --> C[Left: column-1 row+1]
    B --> D[Right: column+1 row+1]
    C --> E[Recurse]
    D --> E
    E --> F[Sort by row then value]
    F --> G[Emit columns in ascending key]
```

## 6. Algorithm/Intuition

Columns are independent groups. DFS or BFS can assign coordinates, but the required tie order is explicit, so every column must be sorted by row and then value.

## 7. Code Explanation

`verticalTraversalDFS` uses `map<int, vector<tuple<int,int,int>>>`. DFS stores the tuple and visits left/right. Each column is sorted by row, then value.
`verticalTraversalBFS` places `(node,col,row)` in a queue. It stores `(row,value)` and sorts each vector. A `map` yields columns in left-to-right order.

## 8. Dry Run table

| Step             | State/action        |
| ---------------- | ------------------- |
| Root             | column0,row0        |
| Left child       | column-1,row1       |
| Right child      | column+1,row1       |
| Right-left child | column0,row2        |
| Sort column0     | row/value ascending |
| Output map       | columns -1,0,1,...  |

## 9. Complexity Analysis

Each node is stored once. DFS/BFS time is **O(n)** before sorting; worst-case sorting can make it **O(n log n)**. Space is **O(n)**.

## 10. Why This Solution Works

The coordinate assignment defines membership in a vertical column. Sorting row first and value second reproduces the exact same-row tie rule; sorted map keys produce left-to-right columns.

## 11. Common Mistakes & Interview Traps

- Do not sort values only; row must be primary.
- Do not output map groups in insertion order.
- Left column is `col-1`, right is `col+1`.
- Include duplicate values; they must remain and sort by row.

## 12. Revision Notes

- Coordinates: left `(r+1,c-1)`, right `(r+1,c+1)`.
- Sort each column by `(row,value)`.
- **Marathi quick recall:** Column गट करा, नंतर row आणि समान row मधील value sort करा.

## 13. Similar Problem Recognition

Vertical/top/bottom view, diagonal traversal, and coordinate-based binary-tree problems.

## 14. 3-5 Final Self-Assessment Questions

1. What coordinates are assigned to a root’s left and right children?
2. Why is value the secondary sort key?
3. Can DFS and BFS give the same final answer after sorting?
