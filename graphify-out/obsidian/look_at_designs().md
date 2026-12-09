---
source_file: "src/gpu/brick_engine.cu"
type: "code"
community: "Community 82"
location: "L360"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_82
---

# look_at_designs()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brick_engine.cu]] · [src/gpu/brick_engine.cu:360](vscode://file/C:/Users/3agamawy/fieldgeom/src/gpu/brick_engine.cu:360)

```text
template <prim::formula::Look kLook>
__global__ __launch_bounds__(128, 4) void look_at_designs(Solids solids, const Ball* body, Poses poses, unsigned base,
                                Again again, Looks looks, unsigned from, unsigned n, unsigned first,
                                float tolerance, Board board, Score* said) {
  const unsigned k = blockIdx.x * blockDim.x + threadIdx.x;
  if (k >= n) {
    return;
  }
  const Saved saved = looks.list[from + k];
  PoseScore o = saved.o;
  const Pose pose = poses[base + saved.pose];
  const Formula design = solids.designs[pose.design];
  if (brep::brick::look_closer<kLook>(design, body, pose, saved.later, solids.count, o)) {
    post(o, saved.pose, first + saved.pose, pose.run, tolerance, board, said);
  } else {
    again.add(saved.pose);
  }
}
```
<!-- context:end -->

## Connections
- [[dot-add()_13]] - `calls` [INFERRED]
- [[Again]] - `references` [EXTRACTED]
- [[Ball]] - `references` [EXTRACTED]
- [[Board]] - `references` [EXTRACTED]
- [[Looks]] - `references` [EXTRACTED]
- [[Poses_6]] - `references` [EXTRACTED]
- [[Score]] - `references` [EXTRACTED]
- [[Solids]] - `references` [EXTRACTED]
- [[brick_engine.cu]] - `contains` [EXTRACTED]
- [[post()_2]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_82