# 22. Generate Parentheses
## 1. Problem Understanding
हे problem दिलेल्या input वर input rule लावून valid result बनवते किंवा मोजते.
- Input: array, string, list, or number as described by the problem.
- Output: valid answer, count, boolean, or node/list as applicable.
- Key invariant: open count and close count prefix invariant.
- Edge focus: n=0.
## 2. Example Understanding
**Example:** n=3 -> 5 valid strings
लहान example हाताने चालवले की state/pointer कसा बदलतो हे लगेच समजते.
Read the example left to right. Identify the base state, the next change, and the final condition. The same trace is useful for hidden cases.
## 3. Problem Identification (including Pattern Recognition Cheat Sheet)
**Main pattern:** **Backtracking and iterative queue**
| Signal                    | Pattern                | Use                   |
| ------------------------- | ---------------------- | --------------------- |
| choices or partial answer | recursion/backtracking | build and prune       |
| sorted or overlap         | binary/pointer/merge   | keep sorted invariant |
| repeated subproblem       | memoization/DP         | reuse state           |
| graph/list/cycle          | visited/pointers       | track cycle or clone  |
| window/frequency          | hash/sliding window    | maintain exact count  |
अजुनच्हा pattern ओळखा: edge case आधी, नंतर main state.
## 4. Different Approaches (brute force first where applicable)
- **Brute force/direct alternative:** Test every candidate or start in simple order. It is easy to reason about but repeats work.
- **Approach 1:** Backtracking.
- **Approach 2:** iterative queue.
- These are the actual approach families represented in `22.cpp`; no invented implementation is added.
## 5. Flowchart using Mermaid `flowchart TD`
```mermaid
flowchart TD
  A[Read input] --> B[Handle edge cases]
  B --> C[Choose 22.cpp approach]
  C --> D[Build candidate or update state]
  D --> E{Rule satisfied?}
  E -->|Yes| F[Update answer]
  E -->|No| G[Skip or prune]
  F --> H[Continue]
  G --> H
  H --> I[Return final result]
```
## 6. Algorithm/Intuition
1. Validate input and handle n=0.
2. Initialize the base state.
3. Maintain the invariant: open count and close count prefix invariant.
4. Update answer or prune an invalid branch.
5. Stop at the end condition and return the result.
**Intuition:** Do not jump to the final answer. Advance a small valid state each time, while ensuring the invariant remains true.
## 7. Code Explanation
- `22.cpp` implements: Backtracking and iterative queue.
- The supporting helper and `main` function build test inputs and compare alternate results.
- Every mutation must be paired with the correct advance, undo, reset, or pointer movement.
- Return types and arguments remain consistent with the problem and this source file.
## 8. Dry Run table
| Step | State/action                  | Result/decision        |
| ---- | ----------------------------- | ---------------------- |
| 1    | Initialize base state         | Edge case ready        |
| 2    | Process first candidate/state | Apply invariant        |
| 3    | Update or reject              | Keep valid result only |
| 4    | Advance/undo/recurse          | Move to next state     |
| 5    | End condition                 | Return final answer    |
## 9. Complexity Analysis
- **Actual approaches:** O(4^n/sqrt(n)) typical output cost; extra O(n).
- **Extra state:** recursion stack, heap, DP array, visited map, or O(1) pointers depending on the method.
- If the answer contains many combinations, output storage/printing also contributes to cost.
## 10. Why This Solution Works
- The invariant is open count and close count prefix invariant.
- Base/end handling covers n=0.
- Invalid states are skipped or pruned; valid states are retained or combined exactly once as intended.
- The termination condition guarantees that all required states are processed or the answer is known.
## 11. Common Mistakes & Interview Traps
- Off-by-one: check `<` versus `<=`, loop boundaries, array ends, and empty input.
- Do not forget duplicate, overflow, null, or boundary cases.
- Undo recursive choices and advance/reset pointers at the correct step.
- Do not add an implementation or condition that is not present in `22.cpp`.
## 12. Revision Notes
**Last-minute recall:** open count and close count prefix invariant.
- Revision flow: pattern -> invariant -> edge -> implementation -> complexity.
- Run one small example by hand before coding.
- If interview time is short, explain correctness first, then state time/space.
## 13. Similar Problem Recognition
- Related problems: 32,78.
- For choices and constraints, try backtracking or DP.
- For sorted/boundary work, try binary search, two pointers, or merge.
- For graph/list reconstruction, use visited maps or fast/slow pointers.
## 14. Final Self-Assessment 3-5 questions
1. What is the main invariant for this problem?
2. How are n=0 handled?
3. What are the time and extra-space costs of each actual approach?
4. Which off-by-one or state-undo bug could occur?
5. Which related problem uses the same recognition pattern?
