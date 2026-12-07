---
source_file: "src/gpu/brick_engine.cu"
type: "code"
community: "Community 132"
location: "L223"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_132
---

# score_poses()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brick_engine.cu]] · [src/gpu/brick_engine.cu:223](vscode://file/C:/Users/3agamawy/fieldgeom/src/gpu/brick_engine.cu:223)

```text
__global__ void score_poses(View view, const Ball* body, unsigned balls, const Pose* poses,
                            unsigned n, unsigned first, float tolerance, Board board, Score* said) {
  const unsigned i = blockIdx.x * blockDim.x + threadIdx.x;
  if (i >= n) {
    return;
  }
  const unsigned run = poses[i].run;
  const brep::brick::PoseScore o = score_pose(view, body, balls, poses[i]);
  unsigned slot = board.open_room;
  if (is_open(o)) {
    slot = atomicAdd(board.open_count, 1U);
  }
  const bool listed = slot < board.open_room;
  const Score s = add_pose(o, first + i, tolerance, listed);
  if (listed) {
    board.open[slot] = {first + i, o.open, s.gouging, s.unsure};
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
- [[Ball]] - `references` [EXTRACTED]
- [[Board]] - `references` [EXTRACTED]
- [[Pose]] - `references` [EXTRACTED]
- [[Score]] - `references` [EXTRACTED]
- [[View]] - `references` [EXTRACTED]
- [[add_pose()]] - `calls` [INFERRED]
- [[brick_engine.cu]] - `contains` [EXTRACTED]
- [[key()]] - `calls` [EXTRACTED]
- [[ordered()]] - `calls` [EXTRACTED]
- [[score_pose()]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Community_132