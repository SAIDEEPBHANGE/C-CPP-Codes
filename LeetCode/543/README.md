# 543. Diameter of Binary Tree

> Standalone DSA notes - simple English + Marathi mix.

## 1. Problem Understanding

Return the longest path length between two nodes, measured in number of edges.

## 2. Example Understanding

Root 1, left 2 with 4/5 and right 3 has diameter 3 (4-2-1-3 or 5-2-1-3).

## 3. Problem Identification with Pattern Recognition Cheat Sheet

**Pattern:**
Postorder DFS. Height plus diameter of left/right at every node.

## 4. Different Approaches (brute force first where applicable)

Brute: for every node, find longest left/right depths by separate DFS. Main: one postorder DFS returns height and updates global diameter.

## 5. Mermaid flowchart TD

```mermaid
flowchart TD
A[Visit node postorder] --> B[Height left]
B --> C[Height right]
C --> D[diameter=max(diameter,left+right)]
D --> E[return 1+max(left,right)]
```

## 6. Algorithm/Intuition

The longest path through a node uses the longest left height plus longest right height.

## 7. Code Explanation

diameterOfBinaryTree uses DFS lambda to return height and update diameter. The iterative version stores order then computes height from leaves to root.

## 8. Dry Run table

| State  | Action                       | Result    | Observation |
| ------ | ---------------------------- | --------- | ----------- |
| Node 2 | left4 height1,right5 height1 | diameter2 | return2     |
| root1  | left2 height2,right3 height1 | diameter3 | return3     |

## 9. Complexity Analysis

Recursive/iterative: O(n) time and O(n) auxiliary space.

## 10. Why This Solution Works

Every possible path has a highest node in postorder; summing left/right heights computes that path exactly.

## 11. Common Mistakes & Interview Traps

- Return edge length without +1 at leaf. Count a node rather than an edge in base case.

## 12. Revision Notes

- **Remember:**
  dfs returns height; global diameter updates l+r.

## 13. Similar Problem Recognition

**Related ideas:**
Maximum path sum, height of tree, longest zigzag path.

## 14. 3-5 Final Self-Assessment

1. Why does height add 1?<br>2. Why are left+right edge lengths diameter?<br>3. What does null return?
