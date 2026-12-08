---
source_file: "src/gpu/brick_engine.cu"
type: "code"
community: "Community 104"
location: "L278"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_104
---

# score_poses()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brick_engine.cu]] · [src/gpu/brick_engine.cu:278](vscode://file/C:/Users/3agamawy/fieldgeom/src/gpu/brick_engine.cu:278)

```text
// kDesigns: there are designs. Without them all their code falls away.
template <bool kAlone, bool kAgain, bool kDesigns>
__global__ void score_poses(Solids solids, const Ball* body, unsigned balls, float reach,
                            Poses poses, unsigned base, Again again, unsigned from,
                            unsigned n, unsigned first, float tolerance, Board board, Score* said) {
  const unsigned k = blockIdx.x * blockDim.x + threadIdx.x;
  if (k >= n) {
    return;
  }
  const unsigned i = kAgain ? again.list[from + k] : k;
  const Pose pose = poses[base + i];
  const unsigned run = pose.run;
  brep::brick::PoseScore o;
  if constexpr (kAlone) {
    const Placed one = only(solids);
    o = brep::brick::score_pose<kAgain>(&one, 1, nullptr, body, balls, reach, pose);
  } else {
    o = brep::brick::score_pose<kAgain>(solids.list, solids.count,
                                        kDesigns ? solids.designs : nullptr, body, balls, reach,
                                        pose);
  }
  if (!kAgain && is_open(o)) {
    again.add(i);
    return;
  }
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
- [[dot-add()_7]] - `calls` [INFERRED]
- [[Again]] - `references` [EXTRACTED]
- [[Ball]] - `references` [EXTRACTED]
- [[Board]] - `references` [EXTRACTED]
- [[Poses_1]] - `references` [EXTRACTED]
- [[Score]] - `references` [EXTRACTED]
- [[Solids]] - `references` [EXTRACTED]
- [[add_pose()]] - `calls` [INFERRED]
- [[brick_engine.cu]] - `contains` [EXTRACTED]
- [[is_open()]] - `calls` [INFERRED]
- [[key()]] - `calls` [EXTRACTED]
- [[only()]] - `calls` [EXTRACTED]
- [[ordered()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_104