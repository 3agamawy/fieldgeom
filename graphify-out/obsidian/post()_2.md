---
source_file: "src/gpu/brick_engine.cu"
type: "code"
community: "Community 82"
location: "L324"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_82
---

# post()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brick_engine.cu]] · [src/gpu/brick_engine.cu:324](vscode://file/C:/Users/3agamawy/fieldgeom/src/gpu/brick_engine.cu:324)

```text
__device__ inline void post(const PoseScore& o, unsigned i, unsigned pose, unsigned run,
                            float tolerance, const Board& board, Score* said) {
  unsigned slot = board.open_room;
  if (is_open(o)) {
    slot = atomicAdd(board.open_count, 1U);
  }
  const bool listed = slot < board.open_room;
  const Score s = add_pose(o, pose, tolerance, listed);
  if (listed) {
    board.open[slot] = {pose, o.open, s.gouging, s.unsure};
  }
  said[i] = s;
  if (s.pose != brep::brick::kNoPose) {
    atomicMin(board.best + run, key(s));
  }
  atomicMin(board.low + run, ordered(s.at_least));
  if (s.gouging != 0U) {
    atomicAdd(board.gouging + run, 1U);
  }
  if (s.unsure != 0U) {
    atomicAdd(board.unsure + run, 1U);
  }
}
```
<!-- context:end -->

## Connections
- [[dot-is_open()]] - `calls` [INFERRED]
- [[Board]] - `references` [EXTRACTED]
- [[PoseScore]] - `references` [EXTRACTED]
- [[Score]] - `references` [EXTRACTED]
- [[add_pose()]] - `calls` [INFERRED]
- [[brick_engine.cu]] - `contains` [EXTRACTED]
- [[key()]] - `calls` [EXTRACTED]
- [[look_at_designs()]] - `calls` [EXTRACTED]
- [[ordered()]] - `calls` [EXTRACTED]
- [[score_poses()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_82