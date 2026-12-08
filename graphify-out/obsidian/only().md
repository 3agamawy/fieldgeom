---
source_file: "src/gpu/brick_engine.cu"
type: "code"
community: "Community 132"
location: "L200"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_132
---

# only()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brick_engine.cu]] · [src/gpu/brick_engine.cu:200](vscode://file/C:/Users/3agamawy/fieldgeom/src/gpu/brick_engine.cu:200)

```text
__device__ inline Placed only(const Solids& solids) {
  Placed one{};
  one.view = solids.alone;
  one.still = 1;
  return one;
}
```
<!-- context:end -->

## Connections
- [[Solids]] - `references` [EXTRACTED]
- [[ask()_1]] - `calls` [EXTRACTED]
- [[brick_engine.cu]] - `contains` [EXTRACTED]
- [[score_poses()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_132