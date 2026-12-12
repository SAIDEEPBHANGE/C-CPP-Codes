# LeetCode 2097 — Valid Arrangement of Pairs

## 1. Problem Understanding

### What is the problem asking?

You are given a list of directed pairs `pairs[i] = [start, end]`.
Each pair represents a directed edge:

- `start` is the source vertex.
- `end` is the destination vertex.
  We must rearrange **all given pairs exactly once** so that the second number of every pair is equal to the first number of the next pair.
  In simple words: प्रत्येक pair एक directed connection आहे. सर्व connections एकदाच वापरून अशी sequence तयार करायची की एका pair चा destination हा पुढच्या pair चा source असेल.

### Given information

- `pairs`: a vector of directed pairs.
- The input guarantees that at least one valid arrangement exists.
- The order of pairs in the input does not have to be preserved.

### What must we return?

Return any valid ordering of all pairs.
For an answer such as `[[a,b], [b,c], [c,d]]`:

- Every original pair must appear exactly once.
- Adjacent pairs must connect: `b == b`, then `c == c`, and so on.

### Important keywords

| Keyword                    | Meaning                                                    |
| -------------------------- | ---------------------------------------------------------- |
| Directed pair `[u, v]`     | An edge from `u` to `v`; direction matters                 |
| Rearrange                  | Original order can change                                  |
| Every pair exactly once    | Each edge must be used once, not necessarily each vertex   |
| Valid arrangement          | Consecutive edges must connect                             |
| At least one answer exists | We do not need to handle impossible input for this problem |

## **Important:** We need to use every **edge** exactly once. A vertex may appear multiple times.

## 2. Example Understanding

### Example 1

**Input**

```text
pairs = [[5,1], [4,5], [11,9], [9,4]]
```

Think of each pair as a directed connection:

```text
5 -> 1
4 -> 5
11 -> 9
9 -> 4
```

One valid chain is:

```text
11 -> 9 -> 4 -> 5 -> 1
```

Convert adjacent vertices back into pairs:

```text
[[11,9], [9,4], [4,5], [5,1]]
```

**Why is it valid?**

- Every original pair is used exactly once.
- The destination of each pair is the source of the next pair.
- Therefore, this is a valid arrangement.

### Example 2

**Input**

```text
pairs = [[1,3], [3,2], [2,1]]
```

Connections:

```text
1 -> 3 -> 2 -> 1
```

**Output**

```text
[[1,3], [3,2], [2,1]]
```

This is a cycle. We can start at any vertex on this cycle and follow each edge once.

### Example 3 — Branching graph

**Input**

```text
pairs = [[1,2], [1,3], [2,1], [3,1]]
```

Possible arrangement:

```text
[[1,2], [2,1], [1,3], [3,1]]
```

Walk:

```text
1 -> 2 -> 1 -> 3 -> 1
```

Notice that vertex `1` is visited multiple times. That is allowed. The restriction is on using every **pair/edge** exactly once.

### Useful edge cases

- **Single edge:** `[[7,8]]` → answer is the same edge.
- **Cycle:** every vertex has equal in-degree and out-degree; any suitable vertex can be the start.
- **Open Eulerian trail:** one vertex has `outdegree - indegree = 1`; this vertex must be the start.
- **Repeated edges:** two identical pairs are still two separate edges and both must be used.
- **Many outgoing edges:** choosing an arbitrary edge and immediately finalizing the route can lead to a wrong result; Hierholzer's algorithm handles this safely.

---

## 3. Problem Identification — Most Important

### How should we recognize the pattern?

Ask these questions before coding:

1. Are the given pairs directed connections?  
   Yes — each `[u, v]` means `u -> v`.
2. Must every pair be used exactly once?  
   Yes — this is an **Eulerian trail** clue.
3. Is the requirement about visiting every vertex once?  
   No — that would suggest a Hamiltonian path/cycle. Here, every edge must be used once.
4. Can a vertex appear more than once?  
   Yes — so do not try to maintain a `visitedVertex` set to prevent revisiting vertices.
5. How do we know where to start?  
   For an Eulerian trail in a directed graph, the start has one extra outgoing edge: `outdegree - indegree = 1`. If all vertices are balanced, it is an Eulerian circuit and we can start from a vertex with an outgoing edge.

### Pattern Recognition Cheat Sheet

| Clue in Question                          | Possible Pattern          | Why?                                      |
| ----------------------------------------- | ------------------------- | ----------------------------------------- |
| Use every edge exactly once               | Eulerian trail/circuit    | Eulerian traversal is defined over edges  |
| Directed pairs `[u,v]`                    | Directed graph            | Each connection has a direction           |
| Consecutive pairs must connect            | Graph traversal           | Destination must match next source        |
| Every vertex exactly once                 | Hamiltonian path/cycle    | Hamiltonian problems are vertex-focused   |
| Find a route using all tickets/edges once | Hierholzer's algorithm    | Builds an Eulerian route                  |
| In-degree and out-degree are relevant     | Eulerian graph conditions | Degree balance identifies trail endpoints |

### Experienced problem solver's thought process

- First convert the input into a graph. A pair is an edge, not a separate independent item.
- Identify what must be used exactly once. Here it is **edges**, so think Eulerian rather than Hamiltonian.
- Check degree balance to determine the start.
- Choose Hierholzer's algorithm because it constructs an Eulerian trail in linear time.
- Verify that the final route contains exactly `E` edges.
  **Interview signal:** If a problem says “use every connection/ticket/edge exactly once”, immediately investigate Eulerian paths.

---

## 4. Different Approaches

Let:

- `V` = number of distinct vertices.
- `E` = number of input pairs/edges.

### Approach 1 — Brute Force Backtracking

**Core intuition:** Try different unused edges from the current vertex. Backtrack when a choice cannot complete a route using all edges.
**Working**

1. Choose a possible starting vertex.
2. From the current vertex, try each outgoing edge that has not been used.
3. Mark that edge as used and move to its destination.
4. If all `E` edges are used, we found an arrangement.
5. If we get stuck early, undo the choice and try another edge.
   **Why it is correct:** It explores possible edge orderings and returns one that uses every edge exactly once.
   **Why it is inefficient:** In the worst case, it may explore a factorial number of edge orders, roughly `O(E!)` (with additional branching and bookkeeping). This is not suitable for large constraints.

- **Pros:** Easy to understand; useful as a conceptual baseline for very small graphs.
- **Cons:** Exponential/factorial search; repeated exploration.
- **Use when:** Tiny input sizes or for understanding the search space.
- **Classification:** Correct but inefficient.

### Approach 2 — Greedy Edge Selection (Not generally correct)

**Core intuition:** At each vertex, choose any currently available outgoing edge and keep moving.
**Why it seems attractive:** It is simple and may work on some examples.
**Why it can fail:** A locally valid edge choice can consume an edge that should be used later to connect another part of the route. A greedy walk may get stuck before using every edge, even though a valid Eulerian trail exists.
A simple walk that gets stuck is not necessarily a complete Eulerian arrangement. Hierholzer's algorithm fixes this by adding completed sub-circuits into the final route in the correct order.

- **Pros:** Simple and fast for a single walk.
- **Cons:** No guarantee of using every edge in a valid final order.
- **Use when:** Do not use as a general solution to this problem.
- **Classification:** Not generally correct.

### Approach 3 — Recursive Hierholzer's Algorithm (Your original approach)

**Core intuition:** Keep following unused outgoing edges. When a vertex has no unused outgoing edges, add it to the route. Reverse the collected route at the end.
This is the approach in your submitted `validArrangement` code.
**Working**

1. Build an adjacency list: `adj[u]` stores all destinations reachable from `u`.
2. Calculate in-degree and out-degree for each vertex.
3. Find the start vertex:
   - If a vertex has `outdegree - indegree == 1`, start there.
   - Otherwise, the graph is an Eulerian circuit; start from a vertex that has an outgoing edge.
4. Run DFS. While the current vertex has outgoing edges:
   - Take one edge.
   - Remove it from the adjacency list so it cannot be reused.
   - Recursively process its destination.
5. When no outgoing edges remain, append the current vertex to `result`.
6. Reverse `result`.
7. Convert every consecutive pair of vertices into an answer edge.
   **Why it works:** A vertex is appended only after all its outgoing edges have been explored. This postorder collection places cycles/subroutes in the correct order when reversed.

- **Pros:** `O(V + E)` time; concise implementation; directly follows Hierholzer's algorithm.
- **Cons:** Recursive DFS can cause stack overflow for a very deep route.
- **Use when:** Recursion depth is safe and a concise implementation is preferred.
- **Classification:** Optimal asymptotic time for this problem.

### Approach 4 — Iterative Hierholzer's Algorithm

**Core intuition:** Same algorithm as recursive Hierholzer, but use an explicit stack instead of the program's call stack.
**Working**

1. Build adjacency list and degree maps.
2. Find the start vertex using degree balance.
3. Push the start vertex onto a stack.
4. While the stack is not empty:
   - If the top vertex has an unused outgoing edge, remove that edge and push its destination.
   - Otherwise, append the top vertex to the route and pop it.
5. Reverse the route and convert consecutive vertices into pairs.

- **Pros:** `O(V + E)` time; avoids recursion-depth risk.
- **Cons:** Slightly more explicit stack logic.
- **Use when:** Input can create a very long traversal; generally a robust implementation choice.
- **Classification:** Optimal asymptotic time.

### Approach 5 — Hierholzer with Edge Indices

**Core intuition:** Store original edge indices in the adjacency list instead of only storing destination vertices.
**Working**

1. For every original edge `pairs[i] = [u,v]`, store index `i` in `graph[u]`.
2. Run Hierholzer's algorithm using the destination `pairs[i][1]`.
3. When an edge is completed, append its index to the route.
4. Reverse the collected indices.
5. Return the original pairs in that index order.

- **Pros:** Preserves the identity of each original edge, including duplicate pairs.
- **Cons:** Requires storing and processing indices; a little more bookkeeping.
- **Use when:** The output must preserve edge metadata or distinguish duplicate edges.
- **Classification:** Optimal asymptotic time.

### Approach comparison

| Approach              |               Time |                     Space | Pros                             | Cons                     |
| --------------------- | -----------------: | ------------------------: | -------------------------------- | ------------------------ |
| Backtracking          | `O(E!)` worst case | `O(V + E)` plus recursion | Simple baseline                  | Too slow for large input |
| Arbitrary greedy walk |       Often `O(E)` |                `O(V + E)` | Simple                           | Not generally correct    |
| Recursive Hierholzer  |         `O(V + E)` |                `O(V + E)` | Concise and optimal              | Recursion stack risk     |
| Iterative Hierholzer  |         `O(V + E)` |                `O(V + E)` | Avoids deep recursion            | Explicit stack required  |
| Edge-index Hierholzer |         `O(V + E)` |                `O(V + E)` | Preserves original edge identity | Extra index bookkeeping  |

## **Best practical choice:** Iterative Hierholzer is robust against recursion depth. Your recursive implementation is also algorithmically optimal in time and is a valid solution when stack depth is safe.

## 5. Flowchart — Mermaid

```mermaid
flowchart TD
    A([Start]) --> B[Read pairs]
    B --> C[Build adjacency list]
    C --> D[Calculate indegree and outdegree]
    D --> E{Any vertex with outdegree - indegree = 1?}
    E -- Yes --> F[Choose that vertex as start]
    E -- No --> G[Choose a vertex with outgoing edge]
    F --> H[Call Hierholzer DFS]
    G --> H
    H --> I{Current vertex has unused outgoing edge?}
    I -- Yes --> J[Take and remove one edge]
    J --> K[DFS on destination]
    K --> I
    I -- No --> L[Append current vertex to result]
    L --> M[DFS returns]
    M --> N[Reverse result]
    N --> O[Convert consecutive vertices into pairs]
    O --> P([Return valid arrangement])
```

### Flowchart explanation

- First, graph तयार करतो आणि प्रत्येक vertex चे incoming/outgoing edges count करतो.
- Degree difference `+1` असलेला vertex सापडला तर तो starting point.
- Otherwise, Eulerian circuit असल्यास कोणताही vertex ज्याला outgoing edge आहे तो start होऊ शकतो.
- DFS मध्ये unused outgoing edge असेल तर तो remove करून पुढे जातो.
- Edges संपल्यावर current vertex result मध्ये append होतो.
- शेवटी result reverse करून consecutive vertices पासून pairs बनवतो.

---

## 6. Algorithm / Final Intuition

### Why Hierholzer?

The problem asks for a route that uses every directed edge exactly once. That is exactly an Eulerian trail problem.
For a directed Eulerian trail:

- One start vertex may have `outdegree = indegree + 1`.
- One end vertex may have `indegree = outdegree + 1`.
- Every other vertex must have equal in-degree and out-degree.
  For an Eulerian circuit, all vertices are balanced.
  The problem guarantees a valid arrangement, so we can rely on the existence of the required Eulerian trail.

### Important variables

| Variable     | Purpose                                             |
| ------------ | --------------------------------------------------- |
| `adj`        | Adjacency list; stores unused outgoing destinations |
| `indegree`   | Number of incoming edges for each vertex            |
| `outdegree`  | Number of outgoing edges for each vertex            |
| `startPoint` | Vertex from which traversal begins                  |
| `result`     | Vertices collected in postorder                     |
| `answer`     | Final ordered list of pairs                         |

### Algorithm steps

1. Build `adj[u]` with every destination `v` from pair `[u,v]`.
2. Count `indegree[v]++` and `outdegree[u]++`.
3. Find the vertex whose degree difference is `+1`; use it as the start. If none exists, use a source vertex from the input.
4. Run Hierholzer DFS:
   - Remove an outgoing edge before exploring it.
   - Continue until no unused outgoing edge remains.
   - Append the current vertex after its outgoing edges are exhausted.
5. Reverse the postorder list.
6. For `i = 1` to `result.size()-1`, add `{result[i-1], result[i]}`.
   **Key observation:** Remove edges while traversing, and append vertices after exhausting their outgoing edges. These two details are central to Hierholzer's algorithm.

---

## 7. Code Explanation — Your Original Code

### Graph state

```cpp
unordered_map<int, vector<int>> adj;
vector<int> result;
```

- `adj`: stores outgoing neighbors for each vertex.
- `result`: stores vertices in the order they finish DFS exploration.
  Using `unordered_map` is useful because vertex labels need not be in a small continuous range.

### DFS function

```cpp
void dfs(int node) {
    while (!adj[node].empty()) {
        int next = adj[node].back();
        adj[node].pop_back();
        dfs(next);
    }
    result.push_back(node);
}
```

Line by line:

- `while (!adj[node].empty())`: current vertex has at least one unused outgoing edge.
- `back()`: choose one outgoing destination.
- `pop_back()`: remove the edge so it cannot be used again.
- `dfs(next)`: continue traversal from the destination.
- `result.push_back(node)`: append the vertex only after all its outgoing edges are consumed.
  **Why append at the end?** This is postorder processing. Reversing this order gives the Eulerian route.

### Build graph and degrees

```cpp
for (int i = 0; i < n; i++) {
    adj[pairs[i][0]].push_back(pairs[i][1]);
    indegree[pairs[i][1]]++;
    outdegree[pairs[i][0]]++;
}
```

For every edge `u -> v`:

- Add `v` to `adj[u]`.
- Increment the incoming count of `v`.
- Increment the outgoing count of `u`.

### Find starting vertex

```cpp
int startPoint = pairs[0][0];
for (auto [node, out] : outdegree) {
    int in = indegree[node];
    if (out - in == 1) {
        startPoint = node;
        break;
    }
}
```

- Default start is the source of the first input pair.
- If a vertex has one extra outgoing edge, it must be the start of an open Eulerian trail.
- If no such vertex exists, the graph is an Eulerian circuit and the default source is valid under the problem guarantee.

### Run DFS and reverse

```cpp
dfs(startPoint);
reverse(result.begin(), result.end());
```

DFS creates the vertices in reverse route order. Reversing restores the forward route.

### Convert vertices into pairs

```cpp
vector<vector<int>> Answer;
for (int i = 1; i < result.size(); i++) {
    Answer.push_back({result[i - 1], result[i]});
}
```

If `result` is:

```text
[11, 9, 4, 5, 1]
```

The resulting edges are:

```text
[11,9], [9,4], [4,5], [5,1]
```

### Bugs and improvement notes

- **No logical bug for the stated LeetCode problem:** the recursive Hierholzer approach is valid because the problem guarantees an Eulerian arrangement.
- `pairs[0]` assumes the input is non-empty. This is safe under the problem constraints, but a reusable function could guard against empty input.
- `result` and `adj` are member variables. You correctly clear both at the start of each call; otherwise, repeated calls on the same `Solution` object could reuse stale state.
- Recursive DFS may reach depth `O(E)`. For a very large chain, this can risk stack overflow. Use iterative Hierholzer if stack depth is a concern.
- `unordered_map` degree lookups such as `indegree[node]` may insert a zero entry for a vertex with no incoming edges. That is harmless here.
- The order in which outgoing edges are selected can change the valid answer. The problem accepts any valid arrangement.

---

## 8. Dry Run

Use:

```text
pairs = [[5,1], [4,5], [11,9], [9,4]]
```

### Degree calculation

| Vertex | In-degree | Out-degree | Difference (`out - in`) |
| ------ | --------: | ---------: | ----------------------: |
| 5      |         1 |          1 |                       0 |
| 1      |         1 |          0 |                      -1 |
| 4      |         1 |          1 |                       0 |
| 11     |         0 |          1 |                      +1 |
| 9      |         1 |          1 |                       0 |

Vertex `11` has difference `+1`, so `startPoint = 11`.

### DFS dry run

For readability, assume each vertex has only the outgoing edge shown below.
| Step | Current vertex | Unused outgoing edge? | Action | `result` after action |
| ---------------: | -------------: | --------------------- | ------------------- | --------------------- |
| 1 | 11 | Yes: `11 -> 9` | Remove edge; DFS(9) | `[]` |
| 2 | 9 | Yes: `9 -> 4` | Remove edge; DFS(4) | `[]` |
| 3 | 4 | Yes: `4 -> 5` | Remove edge; DFS(5) | `[]` |
| 4 | 5 | Yes: `5 -> 1` | Remove edge; DFS(1) | `[]` |
| 5 | 1 | No | Append `1`; return | `[1]` |
| 6 | 5 | No | Append `5`; return | `[1,5]` |
| 7 | 4 | No | Append `4`; return | `[1,5,4]` |
| 8 | 9 | No | Append `9`; return | `[1,5,4,9]` |
| 9 | 11 | No | Append `11`; return | `[1,5,4,9,11]` |
| After reversing: |

```text
result = [11, 9, 4, 5, 1]
```

Convert consecutive vertices:

```text
[[11,9], [9,4], [4,5], [5,1]]
```

### What to notice

- Edges are removed before recursive calls, so no edge is reused.
- Vertices are appended after their outgoing edges are exhausted.
- The collected list is reversed because DFS finishes from the end of the route backward.

---

## 9. Complexity Analysis

Let `V` be the number of distinct vertices and `E` be the number of pairs.

### Time complexity: `O(V + E)`

- Building the adjacency list: `O(E)` expected time using hash maps.
- Calculating degrees: `O(E)`.
- Finding the starting vertex: `O(V)` expected time.
- DFS: every edge is removed and processed exactly once, so `O(E)`.
- Reversing the result: `O(V)`.
- Converting vertices to pairs: `O(E)`.
  Total:

```text
O(V + E)
```

Since each edge is processed a constant number of times, this is linear in the graph size.

### Space complexity: `O(V + E)`

- Adjacency list stores `E` edges.
- Degree maps store up to `V` vertices.
- `result` stores up to `E + 1` vertices.
- Recursive call stack can grow to `O(E)` in the worst case.
  Total auxiliary space is `O(V + E)`.
  **Constraint suitability:** Linear time is suitable for large inputs. The main practical concern in the recursive version is call-stack depth, not asymptotic time.

---

## 10. Why This Solution Works

### Intuitive correctness

1. Every edge is stored once in the adjacency list.
2. When DFS selects an edge, it removes that edge immediately. Therefore, the same stored edge cannot be processed twice.
3. DFS continues until all reachable unused outgoing edges from the current traversal are exhausted.
4. A vertex is appended only after its outgoing edges have been processed.
5. Hierholzer's postorder construction places any completed cycle/subroute into the route at the correct position.
6. Reversing the postorder sequence produces an Eulerian traversal.
7. Consecutive vertices in that traversal define the required directed pairs.
   The graph's Eulerian degree conditions and the problem's guarantee that a valid arrangement exists ensure that starting from the selected vertex can produce a complete route.

### Loop invariant

During DFS:

- Every edge removed from an adjacency list has been selected exactly once.
- No removed edge can be selected again.
- When a vertex is appended to `result`, it has no unused outgoing edge left.

### Why does it terminate?

## Each recursive edge traversal removes one edge. There are only `E` edges, so at most `E` edge-processing steps occur. Once all outgoing edges are exhausted, calls return and append vertices.

## 11. Common Mistakes & Interview Traps

- **Confusing Eulerian and Hamiltonian:** Eulerian = every edge once; Hamiltonian = every vertex once.
- **Tracking visited vertices:** Wrong for this problem. A vertex may need to be visited multiple times.
- **Not removing an edge:** The same edge could be reused, causing an invalid answer.
- **Appending before DFS:** The route order would be incorrect; append after exhausting outgoing edges.
- **Forgetting to reverse:** The DFS postorder is backward.
- **Choosing any start in an open trail:** The start must be the vertex with `outdegree - indegree = 1`.
- **Assuming greedy is always safe:** A locally valid edge choice does not automatically produce a complete route.
- **Ignoring duplicate edges:** Identical pairs are separate edges and each occurrence must be used.
- **Recursive stack overflow:** A long path can create deep recursion; iterative Hierholzer avoids this risk.
- **Not clearing member state:** Reusing the same object without clearing `adj` and `result` can contaminate later calls.

### Interview follow-up questions

1. How would you implement Hierholzer iteratively?
2. How do you identify the start and end of a directed Eulerian trail?
3. What changes if the graph is undirected?
4. Why is a visited-vertex array unsuitable here?
5. How would you preserve the identity of duplicate edges or attach metadata to each edge?

---

## 12. Revision Notes — Quick Recall

### Pattern

**Directed Graph + Eulerian Trail + Hierholzer's Algorithm**

### Identification clues

- Every pair/edge must be used exactly once.
- Consecutive directed edges must connect.
- Vertices may repeat.

### Core intuition

Use Hierholzer's algorithm. Follow and remove unused outgoing edges. When a vertex has no unused outgoing edge, append it to the route. Reverse the postorder result.

### Important observations

- `outdegree - indegree = 1` identifies the start of an open directed trail.
- Balanced degrees indicate an Eulerian circuit.
- Remove edges, not vertices.
- Append vertices after exploring their outgoing edges.

### Algorithm

1. Build adjacency list and degree maps.
2. Find the start vertex.
3. Run Hierholzer DFS or its iterative version.
4. Reverse the collected vertices.
5. Convert consecutive vertices into pairs.

### Complexity

- Time: `O(V + E)`.
- Space: `O(V + E)`.

### Common mistakes

- Using visited vertices.
- Forgetting to remove edges.
- Appending before exploring.
- Forgetting reverse.
- Using an arbitrary start for an open trail.
  **One-line takeaway:** If the question asks to use every edge exactly once, think Eulerian trail and Hierholzer's algorithm.

---

## 13. Similar Problem Recognition

### Related LeetCode problems

| Problem                                                                                       | Connection                                                           | What to remember                                              |
| --------------------------------------------------------------------------------------------- | -------------------------------------------------------------------- | ------------------------------------------------------------- |
| [332. Reconstruct Itinerary](https://leetcode.com/problems/reconstruct-itinerary/)            | Directed edges/tickets must be used once; Eulerian path construction | Often needs lexical ordering, so edge selection order matters |
| [753. Cracking the Safe](https://leetcode.com/problems/cracking-the-safe/)                    | De Bruijn sequence construction uses an Eulerian-cycle idea          | Model states/overlaps as graph edges                          |
| [2097. Valid Arrangement of Pairs](https://leetcode.com/problems/valid-arrangement-of-pairs/) | Direct Eulerian trail problem                                        | Use every directed pair exactly once                          |

### Variations and what changes

- **Lexicographically smallest valid route:** Sort outgoing destinations or use an ordered structure so edge selection follows the required order. The traversal still needs Hierholzer-style postorder.
- **Undirected graph:** Use undirected Eulerian conditions. A connected graph has an Eulerian circuit when all degrees are even, or an Eulerian trail when exactly two vertices have odd degree.
- **Need to return original edge metadata:** Store edge indices in adjacency lists and append indices during traversal.
- **Need to determine whether a route exists:** Check the relevant degree conditions and connectivity of the non-isolated part of the graph.
- **Need to visit each vertex once:** This is a different problem family — Hamiltonian path/cycle — and Hierholzer is not the solution.

### What to remember in interviews

- Clarify whether “every item once” means every **edge** or every **vertex**.
- Translate pairs/tickets/connections into graph edges.
- Check in-degree and out-degree.
- Use Hierholzer when an Eulerian route is required.
- If ordering constraints exist (for example, lexicographically smallest), incorporate them into outgoing-edge selection.

---

## 14. Final Self-Assessment

Try answering these without looking back:

1. A directed graph has one vertex with `outdegree - indegree = 1`. What does this tell you about the Eulerian trail's starting point?
2. Why do we remove an edge from the adjacency list before making the recursive DFS call?
3. Why is appending a vertex after all its outgoing edges are processed essential?
4. What are the time and space complexities in terms of `V` and `E`, and why?
5. If every vertex must be visited exactly once instead of every edge, would Hierholzer's algorithm still solve the problem? Which graph concept would you investigate?

---

## Final Mental Model

```text
Pairs
  -> Directed Graph
  -> In-degree / Out-degree
  -> Find Start
  -> Hierholzer Traversal
  -> Reverse Postorder
  -> Consecutive Vertices Become Pairs
```

**Remember:** Eulerian means every edge exactly once. Hierholzer builds that route efficiently by consuming edges and adding vertices in postorder.
