# 1192. Critical Connections in a Network

## 1. Problem Understanding

Given an undirected connected network, return edges called bridges. A bridge is critical if removing it divides the graph into more than one connected component.

## 2. Example Understanding

In `0-1-2-0` with extra edge `1-3`, the triangle edges are not critical because alternate paths exist. Edge `[1,3]` is critical.

## 3. Problem Identification with Pattern Recognition Cheat Sheet

- **Pattern:** Tarjan bridge/low-link DFS.
- **Recognition:** Remove an edge and check whether graph stays connected.
- **Cheat:** `low[child] > discovery[parent]` identifies a bridge.

## 4. Different Approaches

1. **Brute force (`criticalConnectionsBrute`):** Remove each edge and run graph traversal; mark it if node `0` does not reach every node.
2. **Tarjan DFS (`criticalConnectionsTarjan`):** Assign discovery times and low values in one DFS.

## 5. Mermaid `flowchart TD`

```mermaid
flowchart TD
    A[DFS start node] --> B[Set discovery and low]
    B --> C[Visit neighbor]
    C --> D[Neighbor is parent]
    D -->|Yes| E[Skip]
    D -->|No| F[Already visited]
    F -->|Yes| G[Update low]
    F -->|No| H[DFS child]
    H --> I[Update low from child]
    I --> J[low child greater than discovery parent]
    J -->|Yes| K[Record bridge]
```

## 6. Algorithm/Intuition

`discovery` is DFS entry time. `low` is the earliest discovery time reachable through the node, including back edges. A parent-child edge is a bridge if the child cannot reach the parent or an ancestor.

## 7. Code Explanation

`tarjan` initializes `discovery[node]=low[node]=++timer`. It skips the parent, updates low for visited neighbors, recursively visits new neighbors, and records `{node,next}` when `low[next]>discovery[node]`.
`criticalConnectionsBrute` builds the graph, removes every candidate edge temporarily in `reachesAll`, and adds it if traversal misses a node.

## 8. Dry Run table

| Step                     | State/action          |
| ------------------------ | --------------------- |
| DFS node0                | discovery/low=1       |
| DFS node1                | discovery/low=2       |
| Follow triangle          | Back edge updates low |
| Visit node3              | discovery/low=3       |
| Child3 low > parent1 low | record [1,3]          |

## 9. Complexity Analysis

- Tarjan: **O(n+m)** time and **O(n+m)** graph/DFS space.
- Brute: **O(m(n+m))** time; graph storage is **O(n+m)**.

## 10. Why This Solution Works

Low-link values propagate earliest reachable ancestors. If a child has no back edge to the parent side, removing that parent-child edge separates the child subtree. Cycles keep low values small and prevent false bridges.

## 11. Common Mistakes & Interview Traps

- Do not skip visited-neighbor low updates.
- Skip the immediate parent, not every visited edge.
- The bridge condition is `low[child] > discovery[parent]`, not `>=`.
- Sort answer in the final output if required.

## 12. Revision Notes

- Discovery = when DFS reaches a node.
- Low = earliest reachable discovery time.
- Low child > discovery parent means bridge.
- **Marathi quick recall:** Back edge नसल्यास low[child] मोठा असतो आणि edge bridge असतो.

## 13. Similar Problem Recognition

Articulation points, bridges, biconnected components, strong connectivity, and network failure analysis.

## 14. 3-5 Final Self-Assessment Questions

1. What does `low[node]` represent?
2. Which condition identifies a bridge?
3. Why are triangle cycle edges not bridges?
