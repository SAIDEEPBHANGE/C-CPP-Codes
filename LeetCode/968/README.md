# 968. Binary Tree Cameras

## 1. Problem Understanding

Place the minimum number of cameras on binary-tree nodes. A camera covers itself, its parent, and its two immediate children.

## 2. Example Understanding

A left-skewed short chain can cover three nodes with one camera at the middle node. In a deeper left-skewed chain, two or more cameras may be required.

## 3. Problem Identification with Pattern Recognition Cheat Sheet

- **Pattern:** Bottom-up greedy/tree DP.
- **Recognition:** Minimum covering on a tree, with state depending on children.
- **Key states:** uncovered; covered without camera; covered with camera.

## 4. Different Approaches

1. **Brute force:** Try combinations/subsets of nodes and verify every node is covered. Exponential and not suitable.
2. **DFS state A (`dfsA`):** `0=uncovered`, `1=covered without camera`, `2=camera`; place a camera when a child is uncovered.
3. **DFS state B (`dfsB`):** opposite but equivalent states: `0=camera`, `1=covered without camera`, `2=uncovered/null state`; place a camera and count accordingly.

## 5. Mermaid `flowchart TD`

```mermaid
flowchart TD
    A[Visit left child] --> C[Visit right child]
    C --> D[Are any children uncovered]
    D -->|Yes| E[Place camera at node]
    D -->|No| F[Does a child have camera]
    F -->|Yes| G[Node is covered without camera]
    F -->|No| H[Node is uncovered]
```

## 6. Algorithm/Intuition

Postorder makes decisions after children are known. If a child is uncovered, placing a camera on the current node is necessary. If a child already has a camera, the current node is covered without a camera.

## 7. Code Explanation

In `dfsA`, null returns `1`. If either child is `0`, increment cameras and return `2`; if either child is `2`, return `1`; otherwise return `0`. After DFS, an uncovered root receives a camera.
In `dfsB`, null is state `2`. If a child is `2`, place camera and return `1`; if a child is `1`, return `0`; otherwise return `2`. A final state `2` at root also requires a camera.

## 8. Dry Run table

| Step                   | State/action                          |
| ---------------------- | ------------------------------------- |
| Visit deepest null     | Null state is covered                 |
| Inspect lowest leaf    | Place/resolve based on children       |
| Uncovered child        | Put camera on parent                  |
| Child with camera      | Parent becomes covered without camera |
| Root remains uncovered | Add a camera at root                  |

## 9. Complexity Analysis

Each node is visited once by a DFS. Time is **O(n)** and recursion/stack space is **O(h)**, or **O(n)** in the worst-case skewed tree.

## 10. Why This Solution Works

Children are decided first. If a child is uncovered, the only covering choice is a camera on the parent. Otherwise a node may use a child camera or remain uncovered until its parent decides, producing the minimum greedy placement.

## 11. Common Mistakes & Interview Traps

- Do not give null nodes a requirement to place a camera.
- Do not place a camera on every node.
- Check and count the root separately if its final state is uncovered.
- Keep state meanings consistent within one DFS.

## 12. Revision Notes

- Postorder greedy.
- Null must be a covered state.
- Uncovered child ⇒ camera on parent.
- **Marathi quick recall:** मुलांपासून निर्णय; मुलाचा camera नाही की आई-वडिलावर camera.

## 13. Similar Problem Recognition

House Robber in a tree, minimum vertex cover, minimum dominated set, and other bottom-up tree cover problems.

## 14. 3-5 Final Self-Assessment Questions

1. Why is postorder required?
2. What state does a null node represent?
3. When must the root camera be added separately?
