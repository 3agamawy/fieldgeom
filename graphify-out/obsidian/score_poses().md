---
source_file: "src/gpu/brick_engine.cu"
type: "code"
community: "Community 82"
location: "L349"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_82
---

# score_poses()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brick_engine.cu]] · [src/gpu/brick_engine.cu:349](vscode://file/C:/Users/3agamawy/fieldgeom/src/gpu/brick_engine.cu:349)

```text
template <Field kField, bool kAgain>
__global__ __launch_bounds__(128, !kAgain && kField >= kDesigns ? 3 : 1) void score_poses(Solids solids, const Ball* body, unsigned balls, float reach,
                            Poses poses, unsigned base, Again again, Looks looks, unsigned from,
                            unsigned n, unsigned first, float tolerance, Board board, Score* said) {
  const unsigned k = blockIdx.x * blockDim.x + threadIdx.x;
  if (k >= n) {
    return;
  }
  const unsigned i = kAgain ? again.list[from + k] : k;
  const Pose pose = poses[base + i];
  const unsigned run = pose.run;
  PoseScore o;
  Later later;
  if constexpr (kField == kAloneSolid) {
    const Placed one = only(solids);
    o = brep::brick::score_pose<kAgain>(&one, 1, nullptr, body, balls, reach, pose, later);
  } else {
    o = brep::brick::score_pose<kAgain>(
        kField == kDesigns ? nullptr : solids.list, kField == kDesigns ? 0U : solids.count,
        kField == kSolids ? nullptr : solids.designs, body, balls, reach, pose, later);
  }
  if (!kAgain && (is_open(o) || later.count > Later::kMost)) {
    again.add(i);
  } else if (!kAgain && needs_look(o, later)) {
    looks.list[atomicAdd(looks.count, 1U)] = {o, later, i};
  } else {
    post(o, i, first + i, pose.run, tolerance, board, said);
  }
}
```
<!-- context:end -->

## Connections
- [[dot-add()_15]] - `calls` [INFERRED]
- [[dot-is_open()]] - `calls` [INFERRED]
- [[Again]] - `references` [EXTRACTED]
- [[Ball]] - `references` [EXTRACTED]
- [[Board]] - `references` [EXTRACTED]
- [[Looks]] - `references` [EXTRACTED]
- [[Poses_6]] - `references` [EXTRACTED]
- [[Score]] - `references` [EXTRACTED]
- [[Solids]] - `references` [EXTRACTED]
- [[brick_engine.cu]] - `contains` [EXTRACTED]
- [[needs_look()]] - `calls` [INFERRED]
- [[only()_1]] - `calls` [EXTRACTED]
- [[post()_2]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_82