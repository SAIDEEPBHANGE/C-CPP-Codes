# 994. Rotting Oranges

## 1. Problem Understanding

Fresh oranges become rotten if adjacent (up/down/left/right) to a rotten orange. Each minute all newly adjacent fresh oranges rot together. Return elapsed minutes, or `-1` if a fresh orange remains unreachable.

## 2. Example Understanding

For `[[2,1,1],[1,1,0],[0,1,1]]`, the rotten orange spreads in levels and every fresh orange rots in 4 minutes. A disconnected fresh orange makes the answer `-1`.

## 3. Problem Identification with Pattern Recognition Cheat Sheet

- **Pattern:** Multi-source BFS/minimum-time propagation.
- **Recognition:** Several starting sources spread simultaneously through a grid.
- **Cheat:** enqueue every source at time 0 and process queue levels.

## 4. Different Approaches

1. **Brute-force minute scan:** Scan the whole grid each minute and rot adjacent fresh cells; high repeated cost.
2. **Queue BFS (`orangesRottingBFS`):** Count fresh oranges, enqueue every rotten orange, and process levels.
3. **Priority queue (`orangesRottingHeap`):** Store `(time,row,column)` and process smallest time, a Dijkstra-style alternative.

## 5. Mermaid `flowchart TD`

```mermaid
flowchart TD
    A[Count fresh; enqueue all rotten] --> B[Process current BFS level]
    B --> C[Check four neighbors]
    C --> D[Neighbor is fresh]
    D -->|Yes| E[Change to rotten; decrement fresh; enqueue]
    D -->|No| F[Skip]
    E --> G[Next level]
    G --> H[Fresh is zero]
    H -->|Yes| I[Return elapsed minutes]
    H -->|No| J[Return -1]
```

## 6. Algorithm/Intuition

Every initially rotten orange has distance 0. BFS assigns the earliest time to each fresh orange and naturally processes grid layers by minute.

## 7. Code Explanation

`orangesRottingBFS` counts fresh cells and queues each `2`. For each queue level, it checks four neighbors, changes `1` to `2`, decrements fresh, and queues it. One minute is added when the next level exists.
`orangesRottingHeap` initializes `(0,r,c)` for every rotten cell. Neighbor time is `time+1`; the answer is the largest time processed, and fresh remaining means `-1`.

## 8. Dry Run table

| Step         | State/action                         |
| ------------ | ------------------------------------ |
| Initial scan | Fresh count and all rotten positions |
| Minute 0     | Process every initial rotten orange  |
| Minute 1     | Rot adjacent fresh oranges           |
| Next levels  | Continue 4-direction propagation     |
| Queue empty  | If fresh=0 return minutes, else -1   |

## 9. Complexity Analysis

- BFS: **O(RC)** time and **O(RC)** queue/space.
- Priority queue: **O(RC log(RC))** in the worst case and **O(RC)** space.

## 10. Why This Solution Works

All source oranges start together. A grid cell changes 1→2 once, and the first BFS or minimum-time entry gives the shortest number of minutes to reach it.

## 11. Common Mistakes & Interview Traps

- Do not start BFS from only one rotten orange.
- Do not increment time for one neighbor manually in a way that double counts levels.
- Empty `0` cells are not fresh.
- Fresh oranges remaining after propagation means `-1`.

## 12. Revision Notes

- Multi-source BFS.
- Queue all initial sources.
- Propagate by 4 directions and level.
- **Marathi quick recall:** सर्व rotten orange एकाच वेळी queue करा; प्रत्येक level एक minute.

## 13. Similar Problem Recognition

Flood Fill, 01 Matrix, Nearest Zero, Walls and Gates, and infection/propagation simulations.

## 14. 3-5 Final Self-Assessment Questions

1. Why can all rotten oranges be enqueued together?
2. How does BFS measure elapsed minutes?
3. Why does nonzero fresh count produce `-1`?
