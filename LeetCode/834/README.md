# LeetCode 834: Sum of Distances in Tree

## 1. Problem Understanding

**Problem:** Distance sum for every root.
**Goal:** Return the required result under the problem constraints.
**Input/Output:** Read the provided input, process the stated state, and return the answer. Empty, duplicate, tie, and boundary cases need deliberate handling.
**Key observations:**

- First identify brute force, then preserve the efficient code pattern.
- The answer must remain valid after every input update.
- No constraint should be assumed outside the statement.

## 2. Example Understanding

**Example:** 6-node tree example.
Example मधून candidate आणि state step-by-step update करा, मग final answer verify करा. Tie आणि boundary rule नंतर लागू करा.

## 3. Problem Identification with Pattern Recognition Cheat Sheet

**Main pattern:** Tree rerooting.
| Signal | Likely pattern | Why |
| ----------------------- | --------------- | ---------------------------------------- |
| Sorted/monotonic answer | Binary search | One half can be discarded |
| Repeated subproblem | DP/Memo | Reuse optimal state |
| Top-K or stream | Heap | Keep only useful largest/smallest values |
| Graph/grid connectivity | DFS/BFS/DSU | Explore or group nodes |
| Prefix/suffix ordering | Stack/window/DP | Maintain one best state |
**Recognition:** जर pattern आणि constraints जुळत असील, तर state invariant आधी ठरवा आणि efficient update नंतर implement करा.

## 4. Different Approaches (brute force first when applicable)

DFS at root calculates sum/subtree size; reroot formula answer[child]=answer[node]-subtree[child]+(n-subtree[child]).
The repository code includes these implementations. Read the source to match the exact public method names, but do not mix their states.

## 5. Mermaid `flowchart TD`

```mermaid
flowchart TD
    A[Read input] --> B[Initialize state]
    B --> C[Process candidates]
    C --> D[Update answer]
    D --> E[Handle base and tie cases]
    E --> F[Return result]
```

## 6. Algorithm/Intuition

**Core intuition:** Tree rerooting pattern uses a state that represents all choices that can still affect the final answer.
**Algorithm:**

1. Validate input and initialize answer/state.
2. Construct the structure used by the code.
3. Process values, edges, or intervals in required order.
4. Update answer only when invariant improves.
5. Handle no-answer and tie conditions before return.

## 7. Code Explanation

**Method idea:** reroot all nodes.
**Variables:**

- Answer/result stores the required best or count.
- Auxiliary heap, queue, DP, stack, or graph stores only live candidates.
- Loop boundaries and tie checks prevent index and duplicate errors.

## 8. Dry Run table

| Step/input state | Processing          | Observation/result         |
| ---------------- | ------------------- | -------------------------- |
| Initial          | 6-node tree example | initialize state           |
| First update     | root0 DFS sum       | state/candidate changes    |
| Next update      | move root to child  | best or cover rule applied |
| Final            | apply tie/base rule | required answer returned   |

## 9. Complexity Analysis

O(n).
**Trade-off:** The efficient approach may store a heap, table, queue, or graph state, but avoids repeated recomputation or scanning.

## 10. Why This Solution Works

- The state preserves every choice that can still improve the answer.
- Invalid, dominated, stale, or already-covered states are removed safely.
- Each update follows the problem invariant.
- Base, boundary, and tie rules cover the final result.

## 11. Common Mistakes & Interview Traps

- Off-by-one and loop-direction mistakes.
- Missing empty input or -1/no-answer handling.
- Ignoring duplicate values or lexicographic tie rules.
- Mixing different approaches in the same state or failing to update stale heap/DP entries.
- Using overflow-prone arithmetic for long prefixes, counts, or sums.

## 12. Revision Notes

- **Pattern:** Tree rerooting
- **Approach:** DFS at root calculates sum/subtree size; reroot formula answer[child]=answer[node]-subtree[child]+(n-subtree[child]).
- **Complexity:** O(n)
- **Memory trick:** input -> invariant/state -> local update -> final tie rule.
- **Revision step:** dry-run one normal case and one boundary case.

## 13. Similar Problem Recognition

**Similar problems:** Tree Diameter.
When the statement uses the same state, order, or threshold signal, reuse this pattern while changing only the invariant and base cases.

## 14. 3-5 Final Self-Assessment

1. What is the core invariant for this problem?
2. Why does the selected pattern reduce brute-force work?
3. Which empty, duplicate, tie, or boundary case can fail?
4. What are the exact time and extra-space complexities?
5. Can you explain the code algorithm in Marathi without looking?
