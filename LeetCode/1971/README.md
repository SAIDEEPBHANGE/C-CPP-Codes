# 1971. Find if Path Exists in Graph

## 1. Problem Understanding

Given `n` nodes, undirected edges, a source, and a destination, determine whether a path exists between them.

## 2. Example Understanding

A triangle among nodes `0,1,2` makes `0` and `2` reachable. If nodes `0,1,2` and `3,4,5` are separate components, `0` cannot reach `5`.

## 3. Problem Identification with Pattern Recognition Cheat Sheet

- **Pattern:** Graph connectivity.
- **Recognition:** source/destination reachability or same connected component.
- **Cheat:** BFS/DFS for traversal; DSU for repeated connectivity queries.

## 4. Different Approaches

1. **Repeated path search:** Run traversal until destination for each query; correct but less reusable.
2. **BFS (`validPathBFS`):** Build an adjacency list, mark source, and traverse neighbors.
3. **DSU (`validPathDSU`):** Union edge endpoints, then compare roots for source/destination.

## 5. Mermaid `flowchart TD`

```mermaid
flowchart TD
    A[Build bidirectional graph or DSU] --> B{Choose method}
    B -->|BFS| C[Enqueue source]
    C --> D[Visit unseen neighbors]
    D --> E[Destination reached]
    E -->|Yes| F[Return true]
    E -->|No| G[Continue]
    B -->|DSU| H[Union every edge]
    H --> I[Find both roots]
    I --> J[Roots equal]
```

## 6. Algorithm/Intuition

BFS explores the reachable component. DSU groups nodes connected by edges and gives a fast component-membership test.

## 7. Code Explanation

`validPathBFS` builds the undirected adjacency list, marks source, and queues neighbors. It returns immediately if destination is removed from queue.
`validPathDSU` initializes `parent[i]=i`, unions edge endpoints by rank, and uses path compression in `find`. Source/destination are connected exactly when roots match.

## 8. Dry Run table

| Step              | State/action                   |
| ----------------- | ------------------------------ |
| Start source0     | Mark/queue 0                   |
| Process neighbors | Mark unseen nodes              |
| Destination found | Return true                    |
| Queue exhausted   | Return false                   |
| DSU case          | Union all edges, compare roots |

## 9. Complexity Analysis

- BFS: **O(n+m)** time and **O(n+m)** space.
- DSU: **O((n+m)α(n))** time and **O(n)** space; α is inverse Ackermann.

## 10. Why This Solution Works

BFS marks every reachable node without revisiting it, so destination presence exactly means a path exists. DSU unions endpoints; transitive union memberships represent complete connected components.

## 11. Common Mistakes & Interview Traps

- Add both directions for an undirected edge.
- Mark seen before pushing a neighbor to avoid duplicates.
- In DSU compare `find(source)==find(destination)`.
- Handle source==destination; it should be true for valid node IDs.

## 12. Revision Notes

- Connectivity: BFS/DFS or DSU.
- DSU union edge endpoints; compare roots.
- **Marathi quick recall:** Source आणि destination समान component/root मध्ये असतील तर path आहे.

## 13. Similar Problem Recognition

Number of Provinces, Friend Circles, redundant connection, connected components, and dynamic connectivity.

## 14. 3-5 Final Self-Assessment Questions

1. Why must BFS add both directions?
2. Why does marking seen prevent infinite loops?
3. What does DSU `find` return?
